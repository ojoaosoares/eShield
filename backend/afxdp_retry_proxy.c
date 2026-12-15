/*
 * AF_XDP Userspace Retry Proxy (Split Host Offload Baseline)
 *
 * Receives QUIC Initial packets redirected by afxdp_redirect_xdp via AF_XDP:
 *   - Initial without token -> generates 37B Retry Token + RFC 9001 AES-128-GCM
 *     Retry Integrity Tag in userspace (OpenSSL EVP) and sends Retry via AF_XDP TX.
 *   - Initial with 37B token -> validates token MAC + epoch + IP in userspace,
 *     then injects the validated IP/UDP packet to the local backend via raw socket
 *     preserving the client's original source IP:port.
 */
#define _GNU_SOURCE
#include <arpa/inet.h>
#include <bpf/bpf.h>
#include <bpf/libbpf.h>
#include <dirent.h>
#include <errno.h>
#include <linux/if_ether.h>
#include <linux/if_link.h>
#include <linux/if_xdp.h>
#include <linux/ip.h>
#include <linux/udp.h>
#include <net/if.h>
#include <openssl/evp.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include <xdp/xsk.h>

#include "eshield.h"
#include "afxdp_redirect_xdp.skel.h"

#define NUM_FRAMES      4096
#define RX_FRAMES       2048
#define FRAME_SIZE      XSK_UMEM__DEFAULT_FRAME_SIZE
#define BATCH_SIZE      64

static volatile sig_atomic_t g_stop = 0;

static const uint8_t RFC9001_RETRY_KEY[16] = {
    0xbe, 0x0c, 0x69, 0x0b, 0x9f, 0x66, 0x57, 0x5a,
    0x1d, 0x76, 0x6b, 0x54, 0xe3, 0x68, 0xc8, 0x4e
};
static const uint8_t RFC9001_RETRY_NONCE[12] = {
    0x46, 0x15, 0x99, 0xd3, 0x5d, 0x63, 0x2b, 0xf2,
    0x23, 0x98, 0x25, 0xbb
};

struct global_stats {
    atomic_uint_fast64_t initial_rx;
    atomic_uint_fast64_t retry_tx;
    atomic_uint_fast64_t token_valid;
    atomic_uint_fast64_t token_invalid;
    atomic_uint_fast64_t crypto_fail;
};

struct queue_ctx {
    int queue_id;
    const char *ifname;
    uint16_t port;
    uint32_t k0;
    uint32_t k1;
    uint8_t server_id;
    int raw_fd;
    int xsks_map_fd;
    struct global_stats *stats;
    struct xsk_umem *umem;
    struct xsk_socket *xsk;
    struct xsk_ring_prod fq;
    struct xsk_ring_cons cq;
    struct xsk_ring_cons rx;
    struct xsk_ring_prod tx;
    void *umem_area;
    uint64_t tx_pool[NUM_FRAMES - RX_FRAMES];
    uint32_t tx_free;
};

static void on_sig(int sig)
{
    (void)sig;
    g_stop = 1;
}

static uint32_t cur_epoch(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint64_t ns = (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
    return (uint32_t)(ns >> ESHIELD_EPOCH_SHIFT);
}

static uint16_t ip_csum(const void *buf, size_t len)
{
    const uint16_t *p = buf;
    uint32_t sum = 0;
    while (len > 1) {
        sum += *p++;
        len -= 2;
    }
    if (len)
        sum += *(const uint8_t *)p;
    while (sum >> 16)
        sum = (sum & 0xffff) + (sum >> 16);
    return (uint16_t)~sum;
}

static int parse_varint(const uint8_t *p, const uint8_t *end, uint64_t *val, const uint8_t **next)
{
    if (p >= end)
        return -1;
    uint8_t prefix = p[0] >> 6;
    size_t len = 1U << prefix;
    if (p + len > end)
        return -1;
    uint64_t v = p[0] & 0x3f;
    for (size_t i = 1; i < len; i++)
        v = (v << 8) | p[i];
    *val = v;
    *next = p + len;
    return 0;
}

static int compute_retry_tag(EVP_CIPHER_CTX *ctx, const uint8_t *aad, size_t aad_len, uint8_t tag[16])
{
    int outl = 0;
    if (EVP_EncryptInit_ex(ctx, NULL, NULL, RFC9001_RETRY_KEY, RFC9001_RETRY_NONCE) != 1)
        return -1;
    if (EVP_EncryptUpdate(ctx, NULL, &outl, aad, (int)aad_len) != 1)
        return -1;
    if (EVP_EncryptFinal_ex(ctx, tag, &outl) != 1)
        return -1;
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, 16, tag) != 1)
        return -1;
    return 0;
}

static uint64_t token_mac(uint32_t k0, uint32_t k1, const struct eshield_token *t)
{
    uint32_t m2 = ((uint32_t)t->odcid_len << 24) |
                  ((uint32_t)t->odcid[0] << 16) |
                  ((uint32_t)t->odcid[1] << 8) |
                  (uint32_t)t->odcid[2];
    uint32_t m3 = ((uint32_t)t->odcid[3] << 24) |
                  ((uint32_t)t->odcid[4] << 16) |
                  ((uint32_t)t->odcid[5] << 8) |
                  (uint32_t)t->odcid[6];
    return eshield_siphash64(k0, k1, t->epoch, t->client_ip, m2, m3);
}

static void drain_cq(struct queue_ctx *q)
{
    uint32_t idx = 0;
    unsigned int rcvd = xsk_ring_cons__peek(&q->cq, BATCH_SIZE, &idx);
    for (unsigned int i = 0; i < rcvd; i++) {
        uint64_t addr = *xsk_ring_cons__comp_addr(&q->cq, idx + i);
        if (q->tx_free < (NUM_FRAMES - RX_FRAMES))
            q->tx_pool[q->tx_free++] = addr;
    }
    if (rcvd)
        xsk_ring_cons__release(&q->cq, rcvd);
}

static void handle_packet(struct queue_ctx *q, EVP_CIPHER_CTX *evp_ctx,
                          const uint8_t *pkt, uint32_t len)
{
    if (len < sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr) + 7)
        return;

    const struct ethhdr *eth = (const struct ethhdr *)pkt;
    if (ntohs(eth->h_proto) != ETH_P_IP)
        return;
    const struct iphdr *ip = (const struct iphdr *)(eth + 1);
    if (ip->ihl < 5 || ip->protocol != IPPROTO_UDP)
        return;
    size_t ip_hlen = (size_t)ip->ihl * 4;
    if (len < sizeof(*eth) + ip_hlen + sizeof(struct udphdr) + 7)
        return;
    const struct udphdr *udp = (const struct udphdr *)((const uint8_t *)ip + ip_hlen);
    const uint8_t *quic = (const uint8_t *)(udp + 1);
    const uint8_t *end = pkt + len;

    if (!(quic[0] & 0x80) || ((quic[0] & 0x30) != 0x00))
        return;
    if (quic + 6 > end)
        return;

    uint8_t dcid_len = quic[5];
    const uint8_t *p = quic + 6;
    if (dcid_len > ESHIELD_MAX_CID_LEN || p + dcid_len + 1 > end)
        return;
    const uint8_t *dcid = p;
    p += dcid_len;

    uint8_t scid_len = *p++;
    if (scid_len > ESHIELD_MAX_CID_LEN || p + scid_len + 1 > end)
        return;
    const uint8_t *scid = p;
    p += scid_len;

    uint64_t tok_len = 0;
    const uint8_t *tok = NULL;
    if (parse_varint(p, end, &tok_len, &tok) < 0)
        return;

    atomic_fetch_add(&q->stats->initial_rx, 1);

    if (tok_len == 0) {
        drain_cq(q);
        if (q->tx_free == 0)
            return;
        uint32_t tx_idx = 0;
        if (xsk_ring_prod__reserve(&q->tx, 1, &tx_idx) != 1)
            return;

        uint64_t addr = q->tx_pool[--q->tx_free];
        uint8_t *out = xsk_umem__get_data(q->umem_area, addr);

        /* Build Retry AAD: [odcid_len(1) | odcid | retry_hdr | token(37)] */
        uint8_t aad[256];
        size_t aad_off = 0;
        aad[aad_off++] = dcid_len;
        memcpy(aad + aad_off, dcid, dcid_len);
        aad_off += dcid_len;

        size_t retry_hdr_off = aad_off;
        aad[aad_off++] = 0xf0;
        aad[aad_off++] = 0x00;
        aad[aad_off++] = 0x00;
        aad[aad_off++] = 0x00;
        aad[aad_off++] = 0x01;
        aad[aad_off++] = scid_len;
        memcpy(aad + aad_off, scid, scid_len);
        aad_off += scid_len;
        aad[aad_off++] = ESHIELD_CID_LEN;

        struct eshield_cid new_scid = {0};
        uint32_t ep = cur_epoch();
        new_scid.server_id = q->server_id;
        new_scid.epoch_lsb = (uint8_t)(ep & 0xff);
        uint32_t rnd = (uint32_t)rand() ^ ((uint32_t)q->queue_id << 16);
        memcpy(new_scid.nonce, &rnd, 4);
        new_scid.nonce[4] = (uint8_t)(ep >> 8);
        new_scid.nonce[5] = (uint8_t)scid_len;
        uint32_t m0 = ((uint32_t)new_scid.server_id << 24) |
                      ((uint32_t)new_scid.epoch_lsb << 16) |
                      ((uint32_t)new_scid.nonce[0] << 8) | new_scid.nonce[1];
        uint32_t m1 = ((uint32_t)new_scid.nonce[2] << 24) |
                      ((uint32_t)new_scid.nonce[3] << 16) |
                      ((uint32_t)new_scid.nonce[4] << 8) | new_scid.nonce[5];
        new_scid.mac = eshield_siphash64(q->k0, q->k1, m0, m1, 0, 0);
        memcpy(aad + aad_off, &new_scid, ESHIELD_CID_LEN);
        aad_off += ESHIELD_CID_LEN;

        struct eshield_token t = {0};
        t.epoch = ep;
        t.client_ip = ip->saddr;
        t.odcid_len = dcid_len;
        memcpy(t.odcid, dcid, dcid_len);
        t.mac = token_mac(q->k0, q->k1, &t);
        memcpy(aad + aad_off, &t, ESHIELD_TOKEN_LEN);
        aad_off += ESHIELD_TOKEN_LEN;

        uint8_t tag[ESHIELD_RETRY_TAG_LEN];
        if (compute_retry_tag(evp_ctx, aad, aad_off, tag) != 0) {
            q->tx_pool[q->tx_free++] = addr;
            atomic_fetch_add(&q->stats->crypto_fail, 1);
            return;
        }

        size_t quic_retry_len = (aad_off - retry_hdr_off) + ESHIELD_RETRY_TAG_LEN;
        size_t total_len = sizeof(struct ethhdr) + sizeof(struct iphdr) +
                           sizeof(struct udphdr) + quic_retry_len;

        struct ethhdr *oeth = (struct ethhdr *)out;
        memcpy(oeth->h_dest, eth->h_source, ETH_ALEN);
        memcpy(oeth->h_source, eth->h_dest, ETH_ALEN);
        oeth->h_proto = htons(ETH_P_IP);

        struct iphdr *oip = (struct iphdr *)(oeth + 1);
        memset(oip, 0, sizeof(*oip));
        oip->version = 4;
        oip->ihl = 5;
        oip->ttl = 64;
        oip->protocol = IPPROTO_UDP;
        oip->saddr = ip->daddr;
        oip->daddr = ip->saddr;
        oip->tot_len = htons((uint16_t)(sizeof(*oip) + sizeof(struct udphdr) + quic_retry_len));
        oip->check = ip_csum(oip, sizeof(*oip));

        struct udphdr *oudp = (struct udphdr *)(oip + 1);
        oudp->source = udp->dest;
        oudp->dest = udp->source;
        oudp->len = htons((uint16_t)(sizeof(*oudp) + quic_retry_len));
        oudp->check = 0;

        uint8_t *oquic = (uint8_t *)(oudp + 1);
        memcpy(oquic, aad + retry_hdr_off, aad_off - retry_hdr_off);
        memcpy(oquic + (aad_off - retry_hdr_off), tag, ESHIELD_RETRY_TAG_LEN);

        struct xdp_desc *desc = xsk_ring_prod__tx_desc(&q->tx, tx_idx);
        desc->addr = addr;
        desc->len = (uint32_t)total_len;
        xsk_ring_prod__submit(&q->tx, 1);
        sendto(xsk_socket__fd(q->xsk), NULL, 0, MSG_DONTWAIT, NULL, 0);
        atomic_fetch_add(&q->stats->retry_tx, 1);
        return;
    }

    if (tok_len != ESHIELD_TOKEN_LEN || tok + ESHIELD_TOKEN_LEN > end) {
        atomic_fetch_add(&q->stats->token_invalid, 1);
        return;
    }

    struct eshield_token t;
    memcpy(&t, tok, ESHIELD_TOKEN_LEN);
    uint32_t ep = cur_epoch();
    if (t.odcid_len > ESHIELD_MAX_CID_LEN || t.client_ip != ip->saddr ||
        t.epoch > ep || (ep - t.epoch) > 2 ||
        t.mac != token_mac(q->k0, q->k1, &t)) {
        atomic_fetch_add(&q->stats->token_invalid, 1);
        return;
    }

    atomic_fetch_add(&q->stats->token_valid, 1);

    /* Forward validated Initial+Token to local kernel backend preserving client src IP:port. */
    struct sockaddr_in dst = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = ip->daddr,
    };
    sendto(q->raw_fd, ip, len - sizeof(struct ethhdr), 0,
           (struct sockaddr *)&dst, sizeof(dst));
}

static void *queue_worker(void *arg)
{
    struct queue_ctx *q = arg;
    EVP_CIPHER_CTX *evp_ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(evp_ctx, EVP_aes_128_gcm(), NULL, NULL, NULL);

    struct pollfd pfd = {
        .fd = xsk_socket__fd(q->xsk),
        .events = POLLIN,
    };

    while (!g_stop) {
        int ret = poll(&pfd, 1, 50);
        if (ret <= 0)
            continue;

        uint32_t idx_rx = 0;
        unsigned int rcvd = xsk_ring_cons__peek(&q->rx, BATCH_SIZE, &idx_rx);
        if (!rcvd)
            continue;

        uint32_t idx_fq = 0;
        unsigned int fq_res = xsk_ring_prod__reserve(&q->fq, rcvd, &idx_fq);

        for (unsigned int i = 0; i < rcvd; i++) {
            const struct xdp_desc *desc = xsk_ring_cons__rx_desc(&q->rx, idx_rx + i);
            const uint8_t *pkt = xsk_umem__get_data(q->umem_area, desc->addr);
            handle_packet(q, evp_ctx, pkt, desc->len);
            if (i < fq_res)
                *xsk_ring_prod__fill_addr(&q->fq, idx_fq + i) = desc->addr;
        }
        if (fq_res)
            xsk_ring_prod__submit(&q->fq, fq_res);
        xsk_ring_cons__release(&q->rx, rcvd);
    }

    EVP_CIPHER_CTX_free(evp_ctx);
    return NULL;
}

static int count_rx_queues(const char *ifname)
{
    char path[256];
    snprintf(path, sizeof(path), "/sys/class/net/%s/queues", ifname);
    DIR *d = opendir(path);
    if (!d)
        return 1;
    int cnt = 0;
    struct dirent *de;
    while ((de = readdir(d)) != NULL) {
        if (strncmp(de->d_name, "rx-", 3) == 0)
            cnt++;
    }
    closedir(d);
    return cnt > 0 ? (cnt > 16 ? 16 : cnt) : 1;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ifname> [--port N] [--skb] [--queues N]\n", argv[0]);
        return 1;
    }

    const char *ifname = argv[1];
    uint16_t port = 4433;
    uint32_t xdp_flags = XDP_FLAGS_DRV_MODE;
    int nqueues = 0;

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--port") == 0 && i + 1 < argc)
            port = (uint16_t)atoi(argv[++i]);
        else if (strcmp(argv[i], "--skb") == 0)
            xdp_flags = XDP_FLAGS_SKB_MODE;
        else if (strcmp(argv[i], "--queues") == 0 && i + 1 < argc)
            nqueues = atoi(argv[++i]);
    }

    int ifindex = (int)if_nametoindex(ifname);
    if (ifindex <= 0) {
        perror("if_nametoindex");
        return 1;
    }
    if (nqueues <= 0)
        nqueues = count_rx_queues(ifname);

    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);

    struct afxdp_redirect_xdp *skel = afxdp_redirect_xdp__open_and_load();
    if (!skel) {
        fprintf(stderr, "Failed to load afxdp_redirect_xdp skeleton\n");
        return 1;
    }

    uint32_t zero = 0;
    bpf_map_update_elem(bpf_map__fd(skel->maps.port_map), &zero, &port, BPF_ANY);

    if (bpf_xdp_attach(ifindex, bpf_program__fd(skel->progs.afxdp_redirect_quic),
                       xdp_flags, NULL) < 0) {
        perror("bpf_xdp_attach");
        afxdp_redirect_xdp__destroy(skel);
        return 1;
    }

    int raw_fd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    if (raw_fd < 0) {
        perror("socket(IPPROTO_RAW)");
        bpf_xdp_detach(ifindex, xdp_flags, NULL);
        afxdp_redirect_xdp__destroy(skel);
        return 1;
    }
    int one = 1;
    setsockopt(raw_fd, IPPROTO_IP, IP_HDRINCL, &one, sizeof(one));

    struct global_stats stats = {0};
    struct queue_ctx *qs = calloc((size_t)nqueues, sizeof(*qs));
    pthread_t *ths = calloc((size_t)nqueues, sizeof(*ths));
    int xsks_fd = bpf_map__fd(skel->maps.xsks_map);

    uint32_t k0 = 0x243f6a88U, k1 = 0x85a308d3U;
    for (int i = 0; i < nqueues; i++) {
        struct queue_ctx *q = &qs[i];
        q->queue_id = i;
        q->ifname = ifname;
        q->port = port;
        q->k0 = k0;
        q->k1 = k1;
        q->server_id = 1;
        q->raw_fd = raw_fd;
        q->xsks_map_fd = xsks_fd;
        q->stats = &stats;

        size_t umem_sz = (size_t)NUM_FRAMES * FRAME_SIZE;
        q->umem_area = mmap(NULL, umem_sz, PROT_READ | PROT_WRITE,
                            MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (q->umem_area == MAP_FAILED) {
            perror("mmap");
            return 1;
        }
        struct xsk_umem_config ucfg = {
            .fill_size = RX_FRAMES,
            .comp_size = NUM_FRAMES - RX_FRAMES,
            .frame_size = FRAME_SIZE,
            .frame_headroom = XSK_UMEM__DEFAULT_FRAME_HEADROOM,
        };
        if (xsk_umem__create(&q->umem, q->umem_area, umem_sz, &q->fq, &q->cq, &ucfg) != 0) {
            fprintf(stderr, "xsk_umem__create failed on queue %d\n", i);
            return 1;
        }

        uint32_t idx = 0;
        xsk_ring_prod__reserve(&q->fq, RX_FRAMES, &idx);
        for (uint32_t f = 0; f < RX_FRAMES; f++)
            *xsk_ring_prod__fill_addr(&q->fq, idx + f) = (uint64_t)f * FRAME_SIZE;
        xsk_ring_prod__submit(&q->fq, RX_FRAMES);

        for (uint32_t f = RX_FRAMES; f < NUM_FRAMES; f++)
            q->tx_pool[q->tx_free++] = (uint64_t)f * FRAME_SIZE;

        struct xsk_socket_config scfg = {
            .rx_size = RX_FRAMES,
            .tx_size = NUM_FRAMES - RX_FRAMES,
            .libxdp_flags = XSK_LIBBPF_FLAGS__INHIBIT_PROG_LOAD,
            .xdp_flags = xdp_flags,
            .bind_flags = XDP_USE_NEED_WAKEUP,
        };
        if (xsk_socket__create(&q->xsk, ifname, (uint32_t)i, q->umem,
                               &q->rx, &q->tx, &scfg) != 0) {
            fprintf(stderr, "xsk_socket__create failed on queue %d\n", i);
            return 1;
        }
        int fd = xsk_socket__fd(q->xsk);
        uint32_t qid = (uint32_t)i;
        bpf_map_update_elem(xsks_fd, &qid, &fd, BPF_ANY);
        pthread_create(&ths[i], NULL, queue_worker, q);
    }

    printf("afxdp_retry_proxy attached on %s (queues=%d, port=%u, mode=%s)\n",
           ifname, nqueues, port, xdp_flags == XDP_FLAGS_DRV_MODE ? "drv" : "skb");
    fflush(stdout);

    while (!g_stop) {
        sleep(1);
        printf("[AF_XDP stats] initial_rx=%llu retry_tx=%llu token_valid=%llu token_invalid=%llu crypto_fail=%llu\n",
               (unsigned long long)atomic_load(&stats.initial_rx),
               (unsigned long long)atomic_load(&stats.retry_tx),
               (unsigned long long)atomic_load(&stats.token_valid),
               (unsigned long long)atomic_load(&stats.token_invalid),
               (unsigned long long)atomic_load(&stats.crypto_fail));
        fflush(stdout);
    }

    for (int i = 0; i < nqueues; i++)
        pthread_join(ths[i], NULL);

    bpf_xdp_detach(ifindex, xdp_flags, NULL);
    afxdp_redirect_xdp__destroy(skel);
    return 0;
}
