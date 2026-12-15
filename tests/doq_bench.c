// SPDX-License-Identifier: GPL-2.0
/*
 * doq_bench.c — High-throughput multi-threaded async DoQ (RFC 9250) client
 * using libngtcp2 + GnuTLS + epoll (zero fork/exec). Supports QUIC Retry.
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
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define MAX_SLOTS 64
#define MAX_PKT   1500

/* 2B DoQ length + minimal DNS A query for www.example.com */
static const uint8_t DOQ_QUERY[] = {
    0x00, 0x21,
    0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x03, 'w', 'w', 'w', 0x07, 'e', 'x', 'a', 'm', 'p', 'l', 'e', 0x03, 'c', 'o', 'm', 0x00,
    0x00, 0x01, 0x00, 0x01
};

struct bench_cfg {
    struct sockaddr_in srv;
    int threads;
    int conns_per_thread;
    int duration_s;
};

struct conn_slot {
    int fd;
    int active;
    int query_sent;
    int done;
    ngtcp2_conn *conn;
    ngtcp2_crypto_conn_ref conn_ref;
    gnutls_session_t session;
    struct sockaddr_storage local_addr;
    socklen_t local_len;
    uint64_t start_ns;
    uint8_t rx_buf[64];
    size_t rx_len;
    struct thread_ctx *tctx;
};

struct thread_ctx {
    int id;
    const struct bench_cfg *cfg;
    gnutls_certificate_credentials_t cred;
    int ep;
    uint32_t rng;
    struct conn_slot slots[MAX_SLOTS];
    uint64_t ok_cnt;
    uint64_t err_cnt;
    uint64_t *lats_us;
    size_t lats_cap;
    size_t lats_len;
};

static uint64_t now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static uint32_t xorshift32(uint32_t *s)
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
    struct conn_slot *s = ref->user_data;
    return s->conn;
}

static void rand_cb(uint8_t *dest, size_t destlen, const ngtcp2_rand_ctx *ctx)
{
    (void)ctx;
    uint32_t s = (uint32_t)now_ns() ^ 0x9e3779b9U;
    for (size_t i = 0; i < destlen; i++)
        dest[i] = (uint8_t)xorshift32(&s);
}

static int get_new_cid_cb(ngtcp2_conn *conn, ngtcp2_cid *cid,
                          uint8_t *token, size_t cidlen, void *user_data)
{
    (void)conn;
    (void)user_data;
    uint32_t s = (uint32_t)now_ns() ^ 0x85ebca6bU;
    for (size_t i = 0; i < cidlen; i++)
        cid->data[i] = (uint8_t)xorshift32(&s);
    cid->datalen = cidlen;
    for (size_t i = 0; i < NGTCP2_STATELESS_RESET_TOKENLEN; i++)
        token[i] = (uint8_t)xorshift32(&s);
    return 0;
}

static int recv_stream_data_cb(ngtcp2_conn *conn, uint32_t flags,
                               int64_t stream_id, uint64_t offset,
                               const uint8_t *data, size_t datalen,
                               void *user_data, void *stream_user_data)
{
    (void)conn;
    (void)stream_id;
    (void)offset;
    (void)stream_user_data;
    struct conn_slot *s = user_data;
    size_t room = sizeof(s->rx_buf) - s->rx_len;
    size_t cp = datalen < room ? datalen : room;
    if (cp) {
        memcpy(s->rx_buf + s->rx_len, data, cp);
        s->rx_len += cp;
    }
    if ((flags & NGTCP2_STREAM_DATA_FLAG_FIN) && s->rx_len >= 14) {
        uint8_t rcode = s->rx_buf[5] & 0x0f;
        if (rcode == 0)
            s->done = 1;
    }
    return 0;
}

static void close_slot(struct thread_ctx *t, struct conn_slot *s)
{
    if (s->fd >= 0) {
        epoll_ctl(t->ep, EPOLL_CTL_DEL, s->fd, NULL);
        close(s->fd);
        s->fd = -1;
    }
    if (s->conn) {
        ngtcp2_conn_del(s->conn);
        s->conn = NULL;
    }
    if (s->session) {
        gnutls_deinit(s->session);
        s->session = NULL;
    }
    s->active = 0;
    s->query_sent = 0;
    s->done = 0;
    s->rx_len = 0;
}

static int open_slot(struct thread_ctx *t, struct conn_slot *s, uint64_t ts)
{
    s->fd = socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK, 0);
    if (s->fd < 0)
        return -1;
    if (connect(s->fd, (const struct sockaddr *)&t->cfg->srv, sizeof(t->cfg->srv)) < 0) {
        close(s->fd);
        s->fd = -1;
        return -1;
    }
    s->local_len = sizeof(s->local_addr);
    getsockname(s->fd, (struct sockaddr *)&s->local_addr, &s->local_len);

    ngtcp2_cid dcid, scid;
    dcid.datalen = 8;
    scid.datalen = 8;
    for (size_t i = 0; i < 8; i++) {
        dcid.data[i] = (uint8_t)xorshift32(&t->rng);
        scid.data[i] = (uint8_t)xorshift32(&t->rng);
    }

    ngtcp2_callbacks cb = {
        .client_initial = ngtcp2_crypto_client_initial_cb,
        .recv_crypto_data = ngtcp2_crypto_recv_crypto_data_cb,
        .encrypt = ngtcp2_crypto_encrypt_cb,
        .decrypt = ngtcp2_crypto_decrypt_cb,
        .hp_mask = ngtcp2_crypto_hp_mask_cb,
        .recv_retry = ngtcp2_crypto_recv_retry_cb,
        .recv_stream_data = recv_stream_data_cb,
        .get_new_connection_id = get_new_cid_cb,
        .update_key = ngtcp2_crypto_update_key_cb,
        .delete_crypto_aead_ctx = ngtcp2_crypto_delete_crypto_aead_ctx_cb,
        .delete_crypto_cipher_ctx = ngtcp2_crypto_delete_crypto_cipher_ctx_cb,
        .get_path_challenge_data = ngtcp2_crypto_get_path_challenge_data_cb,
        .rand = rand_cb,
    };

    ngtcp2_settings settings;
    ngtcp2_settings_default(&settings);
    settings.initial_ts = ts;

    ngtcp2_transport_params params;
    ngtcp2_transport_params_default(&params);
    params.initial_max_streams_bidi = 10;
    params.initial_max_streams_uni = 10;
    params.initial_max_data = 262144;
    params.initial_max_stream_data_bidi_local = 65536;
    params.initial_max_stream_data_bidi_remote = 65536;
    params.max_idle_timeout = 2 * NGTCP2_SECONDS;

    ngtcp2_path path = {
        .local = { .addr = (struct sockaddr *)&s->local_addr, .addrlen = s->local_len },
        .remote = { .addr = (struct sockaddr *)&t->cfg->srv, .addrlen = sizeof(t->cfg->srv) },
    };

    if (ngtcp2_conn_client_new(&s->conn, &dcid, &scid, &path, NGTCP2_PROTO_VER_V1,
                               &cb, &settings, &params, NULL, s) != 0) {
        close_slot(t, s);
        return -1;
    }

    if (gnutls_init(&s->session, GNUTLS_CLIENT | GNUTLS_ENABLE_EARLY_DATA) != 0) {
        close_slot(t, s);
        return -1;
    }
    gnutls_priority_set_direct(
        s->session,
        "NORMAL:-VERS-ALL:+VERS-TLS1.3:-CIPHER-ALL:+AES-128-GCM:+AES-256-GCM:"
        "+CHACHA20-POLY1305:+AEAD",
        NULL);
    gnutls_datum_t alpn = { (unsigned char *)"doq", 3 };
    gnutls_alpn_set_protocols(s->session, &alpn, 1, 0);
    gnutls_credentials_set(s->session, GNUTLS_CRD_CERTIFICATE, t->cred);
    s->conn_ref.get_conn = get_conn_cb;
    s->conn_ref.user_data = s;
    gnutls_session_set_ptr(s->session, &s->conn_ref);
    ngtcp2_crypto_gnutls_configure_client_session(s->session);
    ngtcp2_conn_set_tls_native_handle(s->conn, s->session);

    struct epoll_event ev = { .events = EPOLLIN, .data.ptr = s };
    epoll_ctl(t->ep, EPOLL_CTL_ADD, s->fd, &ev);

    s->active = 1;
    s->start_ns = ts;
    s->tctx = t;
    return 0;
}

static void flush_slot(struct conn_slot *s, uint64_t ts)
{
    uint8_t out[MAX_PKT];
    ngtcp2_path_storage ps;
    ngtcp2_path_storage_zero(&ps);
    ngtcp2_pkt_info pi;

    for (;;) {
        ngtcp2_ssize nwrite = 0;
        if (!s->query_sent && ngtcp2_conn_get_handshake_completed(s->conn)) {
            int64_t sid = -1;
            if (ngtcp2_conn_open_bidi_stream(s->conn, &sid, NULL) == 0) {
                ngtcp2_vec vec = { .base = (uint8_t *)DOQ_QUERY, .len = sizeof(DOQ_QUERY) };
                ngtcp2_ssize ndata = 0;
                nwrite = ngtcp2_conn_writev_stream(
                    s->conn, &ps.path, &pi, out, sizeof(out), &ndata,
                    NGTCP2_WRITE_STREAM_FLAG_FIN, sid, &vec, 1, ts);
                if (ndata > 0)
                    s->query_sent = 1;
            } else {
                nwrite = ngtcp2_conn_write_pkt(s->conn, &ps.path, &pi, out, sizeof(out), ts);
            }
        } else {
            nwrite = ngtcp2_conn_write_pkt(s->conn, &ps.path, &pi, out, sizeof(out), ts);
        }

        if (nwrite <= 0)
            break;
        send(s->fd, out, (size_t)nwrite, 0);
    }
}

static void *bench_worker(void *arg)
{
    struct thread_ctx *t = arg;
    gnutls_certificate_allocate_credentials(&t->cred);
    t->ep = epoll_create1(0);

    t->lats_cap = 16384;
    t->lats_us = malloc(t->lats_cap * sizeof(uint64_t));
    t->lats_len = 0;

    uint64_t t_end = now_ns() + (uint64_t)t->cfg->duration_s * 1000000000ULL;
    uint64_t ts = now_ns();
    for (int i = 0; i < t->cfg->conns_per_thread; i++) {
        t->slots[i].fd = -1;
        if (open_slot(t, &t->slots[i], ts) == 0)
            flush_slot(&t->slots[i], ts);
    }

    struct epoll_event events[MAX_SLOTS];
    uint8_t buf[MAX_PKT];

    while ((ts = now_ns()) < t_end) {
        int nfds = epoll_wait(t->ep, events, t->cfg->conns_per_thread, 20);
        ts = now_ns();
        for (int e = 0; e < nfds; e++) {
            struct conn_slot *s = events[e].data.ptr;
            for (;;) {
                ssize_t n = recv(s->fd, buf, sizeof(buf), 0);
                if (n <= 0)
                    break;
                ngtcp2_path path = {
                    .local = { .addr = (struct sockaddr *)&s->local_addr, .addrlen = s->local_len },
                    .remote = { .addr = (struct sockaddr *)&t->cfg->srv, .addrlen = sizeof(t->cfg->srv) },
                };
                ngtcp2_pkt_info pi = {};
                int rv = ngtcp2_conn_read_pkt(s->conn, &path, &pi, buf, (size_t)n, ts);
                if (rv != 0) {
                    t->err_cnt++;
                    close_slot(t, s);
                    if (open_slot(t, s, ts) == 0)
                        flush_slot(s, ts);
                    break;
                }
                if (s->done) {
                    t->ok_cnt++;
                    if (t->lats_len == t->lats_cap) {
                        t->lats_cap *= 2;
                        t->lats_us = realloc(t->lats_us, t->lats_cap * sizeof(uint64_t));
                    }
                    if (t->lats_us)
                        t->lats_us[t->lats_len++] = (ts - s->start_ns) / 1000ULL;
                    close_slot(t, s);
                    if (open_slot(t, s, ts) == 0)
                        flush_slot(s, ts);
                    break;
                }
                flush_slot(s, ts);
            }
        }

        /* Reap timed-out slots (>1s) */
        for (int i = 0; i < t->cfg->conns_per_thread; i++) {
            struct conn_slot *s = &t->slots[i];
            if (!s->active)
                continue;
            if (ts - s->start_ns > 1000000000ULL) {
                t->err_cnt++;
                close_slot(t, s);
                if (open_slot(t, s, ts) == 0)
                    flush_slot(s, ts);
            } else {
                ngtcp2_conn_handle_expiry(s->conn, ts);
                flush_slot(s, ts);
            }
        }
    }

    for (int i = 0; i < t->cfg->conns_per_thread; i++)
        close_slot(t, &t->slots[i]);
    close(t->ep);
    gnutls_certificate_free_credentials(t->cred);
    return NULL;
}

static int cmp_u64(const void *a, const void *b)
{
    uint64_t va = *(const uint64_t *)a;
    uint64_t vb = *(const uint64_t *)b;
    return (va > vb) - (va < vb);
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <ip> <port> [duration_s] [threads] [conns_per_thread]\n", argv[0]);
        return 1;
    }

    struct bench_cfg cfg = {
        .threads = argc >= 5 ? atoi(argv[4]) : 8,
        .conns_per_thread = argc >= 6 ? atoi(argv[5]) : 16,
        .duration_s = argc >= 4 ? atoi(argv[3]) : 8,
    };
    if (cfg.threads < 1) cfg.threads = 1;
    if (cfg.threads > 64) cfg.threads = 64;
    if (cfg.conns_per_thread < 1) cfg.conns_per_thread = 1;
    if (cfg.conns_per_thread > MAX_SLOTS) cfg.conns_per_thread = MAX_SLOTS;

    cfg.srv.sin_family = AF_INET;
    cfg.srv.sin_port = htons((uint16_t)atoi(argv[2]));
    inet_pton(AF_INET, argv[1], &cfg.srv.sin_addr);

    gnutls_global_init();

    pthread_t th[64];
    struct thread_ctx *tctx = calloc((size_t)cfg.threads, sizeof(*tctx));
    for (int i = 0; i < cfg.threads; i++) {
        tctx[i].id = i;
        tctx[i].cfg = &cfg;
        tctx[i].rng = 0x12345678U ^ (uint32_t)(i + 1) * 0x9e3779b9U;
        pthread_create(&th[i], NULL, bench_worker, &tctx[i]);
    }

    uint64_t ok = 0, err = 0;
    size_t tot_lats = 0;
    for (int i = 0; i < cfg.threads; i++) {
        pthread_join(th[i], NULL);
        ok += tctx[i].ok_cnt;
        err += tctx[i].err_cnt;
        tot_lats += tctx[i].lats_len;
    }

    uint64_t *all_lats = tot_lats ? malloc(tot_lats * sizeof(uint64_t)) : NULL;
    size_t off = 0;
    for (int i = 0; i < cfg.threads; i++) {
        if (all_lats && tctx[i].lats_len) {
            memcpy(all_lats + off, tctx[i].lats_us, tctx[i].lats_len * sizeof(uint64_t));
            off += tctx[i].lats_len;
        }
        free(tctx[i].lats_us);
    }
    double p50_ms = 0.0, p95_ms = 0.0;
    if (all_lats && off > 0) {
        qsort(all_lats, off, sizeof(uint64_t), cmp_u64);
        p50_ms = (double)all_lats[off / 2] / 1000.0;
        p95_ms = (double)all_lats[(off * 95) / 100] / 1000.0;
    }
    free(all_lats);

    double qps = (double)ok / (double)cfg.duration_s;
    printf("qps=%.1f ok=%llu err=%llu p50_ms=%.2f p95_ms=%.2f\n",
           qps, (unsigned long long)ok, (unsigned long long)err, p50_ms, p95_ms);
    free(tctx);
    return 0;
}
