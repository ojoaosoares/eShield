// SPDX-License-Identifier: GPL-2.0
/*
 * doq_server.c — Multi-threaded SO_REUSEPORT cooperative DNS-over-QUIC (RFC 9250)
 * server using libngtcp2 + GnuTLS. Extracts ODCID from eShield's 37-byte Retry
 * Token so TLS 1.3 Transport Parameters match RFC 9000 Section 7.3.
 */

#define _GNU_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <gnutls/gnutls.h>
#include <netinet/in.h>
#include <ngtcp2/ngtcp2.h>
#include <ngtcp2/ngtcp2_crypto.h>
#include <ngtcp2/ngtcp2_crypto_gnutls.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "../include/eshield.h"

#define MAX_CONNS 2048
#define MAX_PKT   1500

struct stream_buf {
    int64_t stream_id;
    uint8_t in[512];
    size_t in_len;
    uint8_t out[512];
    size_t out_len;
    size_t out_off;
    int fin_rx;
    int active;
};

struct quic_conn {
    ngtcp2_conn *conn;
    ngtcp2_crypto_conn_ref conn_ref;
    gnutls_session_t session;
    struct sockaddr_storage peer;
    socklen_t peer_len;
    uint8_t scid[NGTCP2_MAX_CIDLEN];
    size_t scid_len;
    struct stream_buf strm;
    uint64_t last_ts;
    int in_use;
};

struct worker_ctx {
    int id;
    const char *bind_ip;
    uint16_t port;
    const char *cert_file;
    const char *key_file;
    gnutls_certificate_credentials_t cred;
    int udp_fd;
    struct sockaddr_storage local_addr;
    socklen_t local_addr_len;
    struct quic_conn conns[MAX_CONNS];
    uint32_t rng;
};

static uint64_t timestamp_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static uint32_t fast_rand(uint32_t *s)
{
    uint32_t x = *s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *s = x;
    return x;
}

static ngtcp2_conn *get_conn_cb(ngtcp2_crypto_conn_ref *ref)
{
    struct quic_conn *c = ref->user_data;
    return c->conn;
}

static void rand_cb(uint8_t *dest, size_t destlen, const ngtcp2_rand_ctx *ctx)
{
    (void)ctx;
    uint32_t s = (uint32_t)timestamp_ns() ^ 0x9e3779b9U;
    for (size_t i = 0; i < destlen; i++)
        dest[i] = (uint8_t)fast_rand(&s);
}

static int get_new_connection_id_cb(ngtcp2_conn *conn, ngtcp2_cid *cid,
                                    uint8_t *token, size_t cidlen, void *user_data)
{
    (void)user_data;
    uint32_t s = (uint32_t)timestamp_ns() ^ (uint32_t)(uintptr_t)conn ^ 0x85ebca6bU;
    for (size_t i = 0; i < cidlen; i++)
        cid->data[i] = (uint8_t)fast_rand(&s);
    cid->datalen = cidlen;
    for (size_t i = 0; i < NGTCP2_STATELESS_RESET_TOKENLEN; i++)
        token[i] = (uint8_t)fast_rand(&s);
    return 0;
}

/* Build minimal RFC 9250 DoQ response (2B len + DNS A=10.10.1.3) for any query. */
static void build_dns_reply(const uint8_t *req, size_t req_len,
                            uint8_t *out, size_t *out_len)
{
    if (req_len < 14) {
        *out_len = 0;
        return;
    }
    const uint8_t *dns = req + 2;
    size_t dlen = req_len - 2;
    if (dlen < 12 || dlen > 256) {
        *out_len = 0;
        return;
    }

    uint8_t resp[512];
    size_t qend = 12;
    while (qend < dlen && dns[qend] != 0)
        qend += 1 + dns[qend];
    qend += 5; /* root label (1B) + QTYPE (2B) + QCLASS (2B) */
    if (qend > dlen || qend + 16 > sizeof(resp)) {
        *out_len = 0;
        return;
    }

    memcpy(resp, dns, qend);
    resp[2] = 0x81; /* QR=1, RD=1 */
    resp[3] = 0x80; /* RA=1, RCODE=0 (NOERROR) */
    resp[6] = 0x00;
    resp[7] = 0x01; /* ANCOUNT = 1 */
    resp[8] = 0x00;
    resp[9] = 0x00;
    resp[10] = 0x00;
    resp[11] = 0x00;

    size_t p = qend;
    uint8_t ans[16] = {
        0xc0, 0x0c, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00,
        0x0e, 0x10, 0x00, 0x04, 10, 10, 1, 3
    };
    memcpy(resp + p, ans, sizeof(ans));
    p += sizeof(ans);

    out[0] = (uint8_t)(p >> 8);
    out[1] = (uint8_t)(p & 0xff);
    memcpy(out + 2, resp, p);
    *out_len = p + 2;
}

static int recv_stream_data_cb(ngtcp2_conn *conn, uint32_t flags,
                               int64_t stream_id, uint64_t offset,
                               const uint8_t *data, size_t datalen,
                               void *user_data, void *stream_user_data)
{
    (void)conn;
    (void)offset;
    (void)stream_user_data;
    struct quic_conn *c = user_data;
    if (!c->strm.active || c->strm.stream_id != stream_id) {
        memset(&c->strm, 0, sizeof(c->strm));
        c->strm.stream_id = stream_id;
        c->strm.active = 1;
    }
    if (c->strm.in_len + datalen <= sizeof(c->strm.in)) {
        memcpy(c->strm.in + c->strm.in_len, data, datalen);
        c->strm.in_len += datalen;
    }
    if (flags & NGTCP2_STREAM_DATA_FLAG_FIN) {
        c->strm.fin_rx = 1;
        build_dns_reply(c->strm.in, c->strm.in_len, c->strm.out, &c->strm.out_len);
        c->strm.out_off = 0;
    }
    return 0;
}

static int acked_stream_data_offset_cb(ngtcp2_conn *conn, int64_t stream_id,
                                       uint64_t offset, uint64_t datalen,
                                       void *user_data, void *stream_user_data)
{
    (void)conn;
    (void)stream_id;
    (void)offset;
    (void)datalen;
    (void)user_data;
    (void)stream_user_data;
    return 0;
}

static void free_conn(struct quic_conn *c)
{
    if (!c->in_use)
        return;
    if (c->conn)
        ngtcp2_conn_del(c->conn);
    if (c->session)
        gnutls_deinit(c->session);
    memset(c, 0, sizeof(*c));
}

static uint32_t cid_hash(const uint8_t *cid, size_t len)
{
    uint32_t h = 2166136261U;
    for (size_t i = 0; i < len; i++) {
        h ^= cid[i];
        h *= 16777619U;
    }
    return h;
}

static struct quic_conn *find_conn(struct worker_ctx *w, const uint8_t *dcid, size_t dcid_len)
{
    uint32_t start = cid_hash(dcid, dcid_len) % MAX_CONNS;
    for (uint32_t step = 0; step < 32; step++) {
        struct quic_conn *c = &w->conns[(start + step) % MAX_CONNS];
        if (c->in_use && c->scid_len == dcid_len &&
            memcmp(c->scid, dcid, dcid_len) == 0)
            return c;
    }
    return NULL;
}

static struct quic_conn *create_conn(struct worker_ctx *w, const ngtcp2_pkt_hd *hd,
                                     const struct sockaddr *peer, socklen_t peer_len,
                                     uint64_t now)
{
    ngtcp2_cid scid;
    if (hd->token.len == sizeof(struct eshield_token) && hd->dcid.datalen == ESHIELD_CID_LEN) {
        scid = hd->dcid;
    } else {
        scid.datalen = 16;
        for (size_t i = 0; i < scid.datalen; i++)
            scid.data[i] = (uint8_t)fast_rand(&w->rng);
    }

    uint32_t start = cid_hash(scid.data, scid.datalen) % MAX_CONNS;
    struct quic_conn *c = NULL;
    for (uint32_t step = 0; step < 32; step++) {
        struct quic_conn *cand = &w->conns[(start + step) % MAX_CONNS];
        if (!cand->in_use) {
            c = cand;
            break;
        }
        if (now - cand->last_ts > 5 * NGTCP2_SECONDS) {
            free_conn(cand);
            c = cand;
            break;
        }
    }
    if (!c)
        return NULL;

    memset(c, 0, sizeof(*c));
    c->in_use = 1;
    c->last_ts = now;
    memcpy(&c->peer, peer, peer_len);
    c->peer_len = peer_len;
    memcpy(c->scid, scid.data, scid.datalen);
    c->scid_len = scid.datalen;

    ngtcp2_callbacks cb = {
        .recv_client_initial = ngtcp2_crypto_recv_client_initial_cb,
        .recv_crypto_data = ngtcp2_crypto_recv_crypto_data_cb,
        .encrypt = ngtcp2_crypto_encrypt_cb,
        .decrypt = ngtcp2_crypto_decrypt_cb,
        .hp_mask = ngtcp2_crypto_hp_mask_cb,
        .recv_stream_data = recv_stream_data_cb,
        .acked_stream_data_offset = acked_stream_data_offset_cb,
        .get_new_connection_id = get_new_connection_id_cb,
        .update_key = ngtcp2_crypto_update_key_cb,
        .delete_crypto_aead_ctx = ngtcp2_crypto_delete_crypto_aead_ctx_cb,
        .delete_crypto_cipher_ctx = ngtcp2_crypto_delete_crypto_cipher_ctx_cb,
        .get_path_challenge_data = ngtcp2_crypto_get_path_challenge_data_cb,
        .rand = rand_cb,
    };

    ngtcp2_settings settings;
    ngtcp2_settings_default(&settings);
    settings.initial_ts = now;

    ngtcp2_transport_params params;
    ngtcp2_transport_params_default(&params);
    params.initial_max_streams_bidi = 100;
    params.initial_max_streams_uni = 100;
    params.initial_max_data = 1048576;
    params.initial_max_stream_data_bidi_local = 262144;
    params.initial_max_stream_data_bidi_remote = 262144;
    params.initial_max_stream_data_uni = 262144;
    params.max_idle_timeout = 5 * NGTCP2_SECONDS;

    /* Cooperative eShield Retry Token ODCID extraction! */
    if (hd->token.len == sizeof(struct eshield_token)) {
        const struct eshield_token *tok = (const struct eshield_token *)hd->token.base;
        if (tok->odcid_len <= NGTCP2_MAX_CIDLEN) {
            ngtcp2_cid_init(&params.original_dcid, tok->odcid, tok->odcid_len);
            params.retry_scid = hd->dcid;
            params.retry_scid_present = 1;
        }
    } else {
        params.original_dcid = hd->dcid;
    }

    ngtcp2_path path = {
        .local = { .addr = (struct sockaddr *)&w->local_addr, .addrlen = w->local_addr_len },
        .remote = { .addr = (struct sockaddr *)peer, .addrlen = peer_len },
    };

    if (ngtcp2_conn_server_new(&c->conn, &hd->scid, &scid, &path, hd->version,
                               &cb, &settings, &params, NULL, c) != 0) {
        free_conn(c);
        return NULL;
    }

    if (gnutls_init(&c->session, GNUTLS_SERVER | GNUTLS_ENABLE_EARLY_DATA |
                    GNUTLS_NO_AUTO_SEND_TICKET) != 0) {
        free_conn(c);
        return NULL;
    }

    gnutls_priority_set_direct(
        c->session,
        "NORMAL:-VERS-ALL:+VERS-TLS1.3:-CIPHER-ALL:+AES-128-GCM:+AES-256-GCM:"
        "+CHACHA20-POLY1305:+AEAD",
        NULL);
    gnutls_datum_t alpn = { (unsigned char *)"doq", 3 };
    gnutls_alpn_set_protocols(c->session, &alpn, 1, GNUTLS_ALPN_MANDATORY);
    gnutls_credentials_set(c->session, GNUTLS_CRD_CERTIFICATE, w->cred);

    c->conn_ref.get_conn = get_conn_cb;
    c->conn_ref.user_data = c;
    gnutls_session_set_ptr(c->session, &c->conn_ref);
    ngtcp2_crypto_gnutls_configure_server_session(c->session);
    ngtcp2_conn_set_tls_native_handle(c->conn, c->session);
    return c;
}

static void flush_conn(struct worker_ctx *w, struct quic_conn *c, uint64_t ts)
{
    uint8_t out[MAX_PKT];
    ngtcp2_path_storage ps;
    ngtcp2_path_storage_zero(&ps);
    ngtcp2_pkt_info pi;

    for (;;) {
        ngtcp2_ssize nwrite = 0;
        if (c->strm.active && c->strm.fin_rx && c->strm.out_off < c->strm.out_len) {
            ngtcp2_vec vec = {
                .base = c->strm.out + c->strm.out_off,
                .len = c->strm.out_len - c->strm.out_off,
            };
            ngtcp2_ssize ndata = 0;
            nwrite = ngtcp2_conn_writev_stream(
                c->conn, &ps.path, &pi, out, sizeof(out), &ndata,
                NGTCP2_WRITE_STREAM_FLAG_FIN, c->strm.stream_id, &vec, 1, ts);
            if (ndata > 0)
                c->strm.out_off += (size_t)ndata;
        } else {
            nwrite = ngtcp2_conn_write_pkt(c->conn, &ps.path, &pi, out, sizeof(out), ts);
        }

        if (nwrite <= 0)
            break;
        sendto(w->udp_fd, out, (size_t)nwrite, 0,
               (struct sockaddr *)&c->peer, c->peer_len);
    }
}

static void *worker_thread(void *arg)
{
    struct worker_ctx *w = arg;

    int ep = epoll_create1(0);
    struct epoll_event ev = { .events = EPOLLIN, .data.fd = w->udp_fd };
    epoll_ctl(ep, EPOLL_CTL_ADD, w->udp_fd, &ev);

    struct epoll_event events[16];
    uint8_t buf[MAX_PKT];
    for (;;) {
        int nfds = epoll_wait(ep, events, 16, 100);
        uint64_t now = timestamp_ns();
        for (int e = 0; e < nfds; e++) {
            for (;;) {
                struct sockaddr_storage peer;
                socklen_t plen = sizeof(peer);
                ssize_t n = recvfrom(w->udp_fd, buf, sizeof(buf), 0,
                                     (struct sockaddr *)&peer, &plen);
                if (n <= 0)
                    break;

                ngtcp2_version_cid vc;
                if (ngtcp2_pkt_decode_version_cid(&vc, buf, (size_t)n, 16) < 0)
                    continue;

                struct quic_conn *c = find_conn(w, vc.dcid, vc.dcidlen);
                if (!c) {
                    if (!(buf[0] & 0x80))
                        continue;
                    ngtcp2_pkt_hd hd;
                    if (ngtcp2_pkt_decode_hd_long(&hd, buf, (size_t)n) < 0)
                        continue;
                    if (hd.type != NGTCP2_PKT_INITIAL)
                        continue;
                    c = create_conn(w, &hd, (struct sockaddr *)&peer, plen, now);
                    if (!c)
                        continue;
                }

                c->last_ts = now;
                ngtcp2_path path = {
                    .local = { .addr = (struct sockaddr *)&w->local_addr, .addrlen = w->local_addr_len },
                    .remote = { .addr = (struct sockaddr *)&peer, .addrlen = plen },
                };
                ngtcp2_pkt_info pi = {};
                int rv = ngtcp2_conn_read_pkt(c->conn, &path, &pi, buf, (size_t)n, now);
                if (rv != 0) {
                    free_conn(c);
                    continue;
                }
                flush_conn(w, c, now);
            }
        }
    }
    return NULL;
}

int main(int argc, char **argv)
{
    const char *bind_ip = argc >= 2 ? argv[1] : "0.0.0.0";
    uint16_t port = argc >= 3 ? (uint16_t)atoi(argv[2]) : 853;
    const char *cert_file = argc >= 4 ? argv[3] : "/tmp/doq_cert.pem";
    const char *key_file = argc >= 5 ? argv[4] : "/tmp/doq_key.pem";
    int nthreads = argc >= 6 ? atoi(argv[5]) : (int)sysconf(_SC_NPROCESSORS_ONLN);
    if (nthreads < 1) nthreads = 1;
    if (nthreads > 64) nthreads = 64;

    gnutls_global_init();

    printf("eShield cooperative DoQ server listening on %s:%u (%d threads, SO_REUSEPORT)\n",
           bind_ip, port, nthreads);
    fflush(stdout);

    pthread_t th[64];
    struct worker_ctx *workers = calloc((size_t)nthreads, sizeof(*workers));
    struct sockaddr_in sin = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
    };
    inet_pton(AF_INET, bind_ip, &sin.sin_addr);

    for (int i = 0; i < nthreads; i++) {
        workers[i].id = i;
        workers[i].bind_ip = bind_ip;
        workers[i].port = port;
        workers[i].cert_file = cert_file;
        workers[i].key_file = key_file;
        workers[i].rng = 0x9e3779b9U ^ (uint32_t)(i + 1) * 0x85ebca6bU;

        if (gnutls_certificate_allocate_credentials(&workers[i].cred) != 0 ||
            gnutls_certificate_set_x509_key_file(workers[i].cred, cert_file, key_file,
                                                 GNUTLS_X509_FMT_PEM) != 0) {
            fprintf(stderr, "Worker %d failed to load cert/key\n", i);
            return 1;
        }
        workers[i].udp_fd = socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK, 0);
        if (workers[i].udp_fd < 0) {
            perror("socket");
            return 1;
        }
        int one = 1;
        setsockopt(workers[i].udp_fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
        setsockopt(workers[i].udp_fd, SOL_SOCKET, SO_REUSEPORT, &one, sizeof(one));
        if (bind(workers[i].udp_fd, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
            perror("bind");
            return 1;
        }
        memcpy(&workers[i].local_addr, &sin, sizeof(sin));
        workers[i].local_addr_len = sizeof(sin);
    }

    for (int i = 0; i < nthreads; i++)
        pthread_create(&th[i], NULL, worker_thread, &workers[i]);
    for (int i = 0; i < nthreads; i++)
        pthread_join(th[i], NULL);
    return 0;
}
