// SPDX-License-Identifier: GPL-2.0
/*
 * eshield_xdp.c — Stateless XDP QUIC / DoQ DDoS Shield.
 *
 * 1. Initial (no token)  -> XDP_TX stateless Retry + AES-128-GCM Integrity Tag (kfunc)
 * 2. Initial (with token)-> Validate MAC + epoch + IP + rotating Bloom filter (anti-replay)
 * 3. Short Header (1-RTT)-> Validate DCID MAC in O(1), drop forged packets before sk_buff
 */

#include <linux/bpf.h>
#include <linux/if_ether.h>
#include <linux/ip.h>
#include <linux/udp.h>
#include <linux/in.h>
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_endian.h>
#include "eshield.h"
#include "eshield_ml_models.h"

extern int bpf_xdp_quic_retry_tag(const void *aad, __u32 aad__sz,
                                  void *tag_out, __u32 tag_out__sz) __ksym __weak;

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, struct eshield_config);
} config_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 2);
    __type(key, __u32);
    __type(value, struct eshield_keys);
} keys_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, __u32);
} active_key_slot SEC(".maps");

struct global_state {
    __u64 cpu_votes;
    __u32 state;
    __u32 pad;
    __u64 last_active_ns;
};

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, struct global_state);
} global_state_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_PERCPU_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, struct eshield_stats);
} stats_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_PROG_ARRAY);
    __uint(max_entries, 2);
    __type(key, __u32);
    __type(value, __u32);
} tail_progs SEC(".maps");

struct eshield_retry_scratch {
    __u64 cur_epoch;
    __be32 client_ip;
    __u8 odcid_len;
    __u8 client_scid_len;
    __u8 pad[2];
    __u8 odcid[ESHIELD_MAX_CID_LEN];
    __u8 client_scid[ESHIELD_MAX_CID_LEN];
};

struct {
    __uint(type, BPF_MAP_TYPE_PERCPU_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, struct eshield_retry_scratch);
} retry_scratch_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_PERCPU_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, struct eshield_nn_scratch);
} nn_scratch_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, ESHIELD_BLOOM_WORDS);
    __type(key, __u32);
    __type(value, __u64);
} bloom_a SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, ESHIELD_BLOOM_WORDS);
    __type(key, __u32);
    __type(value, __u64);
} bloom_b SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_RINGBUF);
    __uint(max_entries, 256 * 1024);
} feat_rb SEC(".maps");

static __always_inline __u16 ip_csum(struct iphdr *ip)
{
    __u32 csum = 0;
    __u16 *p = (__u16 *)ip;
    ip->check = 0;
    for (int i = 0; i < 10; i++)
        csum += p[i];
    csum = (csum >> 16) + (csum & 0xffff);
    csum += (csum >> 16);
    return (__u16)~csum;
}

static __always_inline __u64 token_mac(__u32 k0, __u32 k1, const struct eshield_token *t)
{
    __u32 w2 = ((__u32)t->odcid_len << 24) | ((__u32)t->odcid[0] << 16) |
               ((__u32)t->odcid[1] << 8) | (__u32)t->odcid[2];
    __u32 w3 = ((__u32)t->odcid[3] << 24) | ((__u32)t->odcid[4] << 16) |
               ((__u32)t->odcid[5] << 8) | (__u32)t->odcid[6];
    return eshield_siphash64(k0, k1, t->epoch, t->client_ip, w2, w3);
}

static __always_inline __u64 cid_mac(__u32 k0, __u32 k1, const struct eshield_cid *c)
{
    __u32 m0 = ((__u32)c->server_id << 24) | ((__u32)c->epoch_lsb << 16) |
               ((__u32)c->nonce[0] << 8) | (__u32)c->nonce[1];
    __u32 m1 = ((__u32)c->nonce[2] << 24) | ((__u32)c->nonce[3] << 16) |
               ((__u32)c->nonce[4] << 8) | (__u32)c->nonce[5];
    return eshield_siphash64(k0, k1, m0, m1, 0, 0);
}

/* Counting Bloom (8-bit saturating counters, threshold ESHIELD_BLOOM_MAX_USES):
 * allows legitimate multi-Initial handshakes (kdig/quiche) while blocking floods. */
static __always_inline int bloom_check_and_set(__u32 active_bloom, __u64 mac)
{
    __u32 s1 = (__u32)mac & ESHIELD_BLOOM_SLOTMASK;
    __u32 s2 = (__u32)(mac >> 32) & ESHIELD_BLOOM_SLOTMASK;
    __u32 idx1 = s1 >> 3;
    __u32 idx2 = s2 >> 3;
    __u32 sh1 = (s1 & 7U) << 3;
    __u32 sh2 = (s2 & 7U) << 3;

    void *map = active_bloom ? (void *)&bloom_b : (void *)&bloom_a;
    __u64 *w1 = bpf_map_lookup_elem(map, &idx1);
    __u64 *w2 = bpf_map_lookup_elem(map, &idx2);
    if (!w1 || !w2)
        return 0;

    __u32 c1 = (__u32)((*w1 >> sh1) & 0xffU);
    __u32 c2 = (__u32)((*w2 >> sh2) & 0xffU);
    if (c1 >= ESHIELD_BLOOM_MAX_USES && c2 >= ESHIELD_BLOOM_MAX_USES)
        return 1;

    if (c1 < 200U)
        __sync_fetch_and_add(w1, 1ULL << sh1);
    if (c2 < 200U)
        __sync_fetch_and_add(w2, 1ULL << sh2);
    return 0;
}

static __always_inline const struct eshield_keys *get_keys(void)
{
    __u32 zero = 0;
    __u32 *slot = bpf_map_lookup_elem(&active_key_slot, &zero);
    __u32 idx = slot ? (*slot & 1U) : 0;
    return bpf_map_lookup_elem(&keys_map, &idx);
}

static __always_inline __u32 get_eff_state(const struct eshield_stats *st)
{
    __u32 zero = 0;
    struct global_state *gs = bpf_map_lookup_elem(&global_state_map, &zero);
    if (gs) {
        if (gs->state == ESHIELD_STATE_ACTIVE)
            return ESHIELD_STATE_ACTIVE;
        if (st->state == ESHIELD_STATE_OFF && gs->state != ESHIELD_STATE_OFF)
            return gs->state;
    }
    return st->state;
}

static __always_inline int handle_short_header(const struct eshield_config *cfg,
                                               const struct eshield_keys *keys,
                                               struct eshield_stats *st,
                                               __u8 *quic, void *data_end)
{
    if (!cfg->enforce_cid)
        return XDP_PASS;
    if (cfg->on_demand && get_eff_state(st) == ESHIELD_STATE_OFF)
        return XDP_PASS;

    if ((void *)(quic + 1 + ESHIELD_CID_LEN) > data_end) {
        st->short_dropped++;
        return XDP_DROP;
    }

    struct eshield_cid cid;
    __builtin_memcpy(&cid, quic + 1, sizeof(cid));

    __u64 mac_cur = cid_mac(keys->k0, keys->k1, &cid);
    if (cid.mac == mac_cur) {
        st->short_valid++;
        return XDP_PASS;
    }

    if (keys->rot_epoch) {
        __u64 mac_prev = cid_mac(keys->k0_prev, keys->k1_prev, &cid);
        if (cid.mac == mac_prev) {
            st->short_valid++;
            return XDP_PASS;
        }
    }

    st->short_dropped++;
    return XDP_DROP;
}

SEC("xdp")
int eshield_retry_tail(struct xdp_md *ctx)
{
    __u32 zero = 0;
    const struct eshield_config *cfg = bpf_map_lookup_elem(&config_map, &zero);
    const struct eshield_keys *keys = get_keys();
    struct eshield_stats *st = bpf_map_lookup_elem(&stats_map, &zero);
    struct eshield_retry_scratch *rs = bpf_map_lookup_elem(&retry_scratch_map, &zero);
    if (!cfg || !keys || !st || !rs)
        return XDP_PASS;

    __u32 cur_epoch = (__u32)rs->cur_epoch;
    __u8 odcid_len = rs->odcid_len;
    __u8 client_scid_len = rs->client_scid_len;
    __be32 client_ip = rs->client_ip;

    if (!bpf_ksym_exists(bpf_xdp_quic_retry_tag)) {
        st->crypto_fail++;
        return XDP_PASS;
    }
    if (odcid_len > ESHIELD_MAX_CID_LEN || client_scid_len > ESHIELD_MAX_CID_LEN)
        return XDP_DROP;

    /* Build Retry packet directly in retry_buf (max 80B) and Retry Pseudo-Packet
     * in pseudo (max 101B) so we can copy retry_buf with a fixed memcpy. */
    __u8 pseudo[128];
    __u8 retry_buf[80];
    __builtin_memset(pseudo, 0, sizeof(pseudo));
    __builtin_memset(retry_buf, 0, sizeof(retry_buf));

    __u32 p = 0;
    pseudo[p++] = odcid_len;
    for (int i = 0; i < ESHIELD_MAX_CID_LEN; i++) {
        if (i < odcid_len && p < sizeof(pseudo))
            pseudo[p++] = rs->odcid[i];
    }

    __u32 r = 0;
    /* Retry Long Header: 1 (Form=1, Fixed=1, Type=3=Retry, Unused=0) -> 0xf0 */
    retry_buf[r++] = 0xf0;
    retry_buf[r++] = 0x00;
    retry_buf[r++] = 0x00;
    retry_buf[r++] = 0x00;
    retry_buf[r++] = 0x01; /* QUIC v1 */

    /* Retry DCID = client's SCID */
    retry_buf[r++] = client_scid_len;
    for (int i = 0; i < ESHIELD_MAX_CID_LEN; i++) {
        if (i < client_scid_len && r < sizeof(retry_buf))
            retry_buf[r++] = rs->client_scid[i];
    }

    /* Retry SCID = authenticated 16-byte eShield CID */
    if (r + 1 + ESHIELD_CID_LEN > sizeof(retry_buf))
        return XDP_DROP;
    retry_buf[r++] = ESHIELD_CID_LEN;

    struct eshield_cid scid = {
        .server_id = cfg->server_id,
        .epoch_lsb = (__u8)(cur_epoch & 0xffU),
    };
    __u32 r0 = bpf_get_prandom_u32();
    __u32 r1 = bpf_get_prandom_u32();
    scid.nonce[0] = (__u8)r0;
    scid.nonce[1] = (__u8)(r0 >> 8);
    scid.nonce[2] = (__u8)(r0 >> 16);
    scid.nonce[3] = (__u8)(r0 >> 24);
    scid.nonce[4] = (__u8)r1;
    scid.nonce[5] = (__u8)(r1 >> 8);
    scid.mac = cid_mac(keys->k0, keys->k1, &scid);
    __builtin_memcpy(&retry_buf[r], &scid, sizeof(scid));
    r += sizeof(scid);

    /* Retry Token (37 bytes) */
    if (r + sizeof(struct eshield_token) > sizeof(retry_buf))
        return XDP_DROP;
    struct eshield_token tok = {
        .epoch = cur_epoch,
        .client_ip = client_ip,
        .odcid_len = odcid_len,
    };
    for (int i = 0; i < ESHIELD_MAX_CID_LEN; i++) {
        if (i < odcid_len)
            tok.odcid[i] = rs->odcid[i];
    }
    tok.mac = token_mac(keys->k0, keys->k1, &tok);
    __builtin_memcpy(&retry_buf[r], &tok, sizeof(tok));
    r += sizeof(tok);

    if (p + r > sizeof(pseudo))
        return XDP_DROP;
    __builtin_memcpy(&pseudo[p], retry_buf, sizeof(retry_buf));
    p += r;

    __u8 tag[ESHIELD_RETRY_TAG_LEN];
    if (bpf_xdp_quic_retry_tag(pseudo, p, tag, sizeof(tag))) {
        st->crypto_fail++;
        return XDP_PASS;
    }

    __u32 retry_body_len = r;
    __u64 new_udp_payload = (__u64)retry_body_len + ESHIELD_RETRY_TAG_LEN;
    __u64 new_pkt_len = sizeof(struct ethhdr) + sizeof(struct iphdr) +
                        sizeof(struct udphdr) + new_udp_payload;

    void *data = (void *)(long)ctx->data;
    void *data_end = (void *)(long)ctx->data_end;
    volatile __s64 cur_len = (__s64)((long)data_end - (long)data);
    __s32 delta = (__s32)((__s64)new_pkt_len - cur_len);
    if (bpf_xdp_adjust_tail(ctx, delta))
        return XDP_DROP;

    data = (void *)(long)ctx->data;
    data_end = (void *)(long)ctx->data_end;
    if ((__u8 *)data + sizeof(struct ethhdr) + sizeof(struct iphdr) +
        sizeof(struct udphdr) > (__u8 *)data_end)
        return XDP_DROP;

    struct ethhdr *eth = data;
    struct iphdr *ip = (void *)(eth + 1);
    struct udphdr *udp = (void *)(ip + 1);

    /* Swap L2/L3/L4 addresses */
    __u8 tmp_mac[ETH_ALEN];
    __builtin_memcpy(tmp_mac, eth->h_dest, ETH_ALEN);
    __builtin_memcpy(eth->h_dest, eth->h_source, ETH_ALEN);
    __builtin_memcpy(eth->h_source, tmp_mac, ETH_ALEN);

    __be32 tmp_ip = ip->saddr;
    ip->saddr = ip->daddr;
    ip->daddr = tmp_ip;
    ip->tot_len = bpf_htons((__u16)(sizeof(*ip) + sizeof(*udp) + new_udp_payload));
    ip->ttl = 64;
    ip->check = ip_csum(ip);

    __be16 tmp_port = udp->source;
    udp->source = udp->dest;
    udp->dest = tmp_port;
    udp->len = bpf_htons((__u16)(sizeof(*udp) + new_udp_payload));
    udp->check = 0; /* Valid in IPv4 UDP (RFC 768) */

    __u32 hdr_off = sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr);
    if (retry_body_len == 0 || retry_body_len > sizeof(retry_buf))
        return XDP_DROP;
    if (bpf_xdp_store_bytes(ctx, hdr_off, retry_buf, retry_body_len))
        return XDP_DROP;
    if (bpf_xdp_store_bytes(ctx, hdr_off + retry_body_len, tag, ESHIELD_RETRY_TAG_LEN))
        return XDP_DROP;

    st->retry_tx++;
    if (cfg->on_demand && st->win_pkts >= ESHIELD_WIN_PKTS) {
        st->pending_rc = XDP_TX;
        bpf_tail_call(ctx, &tail_progs, 0);
    }
    return XDP_TX;
}

static __always_inline void ml_extract_features(const struct eshield_config *cfg,
                                                const struct eshield_stats *st,
                                                __u64 dt_ns,
                                                __s64 f[ESHIELD_DT_NFEAT])
{
    __u64 samp = st->win_samples;
    __u64 pps = ((__u64)st->win_pkts * 1000000000ULL) / dt_ns;
    __u64 bps = ((st->win_bytes << 3) * 1000000000ULL) / dt_ns;

    f[0]  = st->win_cid_cnt ? ((__s64)st->win_dcid_sum * 1000LL) / st->win_cid_cnt : 8000LL;
    f[1]  = st->win_cid_cnt ? ((__s64)st->win_scid_sum * 1000LL) / st->win_cid_cnt : 0LL;
    f[2]  = (__s64)st->win_pkts * 1000LL;
    f[3]  = f[2];
    f[4]  = 0;
    f[5]  = (__s64)st->win_bytes * 1000LL;
    f[6]  = (__s64)bps * 1000LL;
    f[7]  = (__s64)pps * 1000LL;
    f[8]  = (__s64)(st->win_initial << 3) * 1000LL;
    f[9]  = 0;
    f[10] = 0;
    f[11] = (__s64)(st->win_short << 3) * 1000LL;
    f[12] = f[8];
    f[13] = ((__s64)st->win_initial * 1000000LL) / samp;
    f[14] = ((__s64)st->win_short * 1000000LL) / samp;
    f[15] = f[13];
    f[16] = ((__s64)st->win_bytes * 1000LL) / samp;
    f[17] = (__s64)st->win_max_seg * 1000LL;
    f[18] = (__s64)st->win_min_seg * 1000LL;
    f[19] = ((__s64)st->win_hdr_bytes * 1000LL) / samp;
    f[20] = (cfg->udp_port == 443) ? 1000LL : 0LL;
}

static __always_inline void dump_feat_event(const struct eshield_config *cfg,
                                            __u64 now_ns,
                                            const __s64 f[ESHIELD_DT_NFEAT])
{
    if (!cfg->dump_features)
        return;
    struct eshield_feat_event *ev = bpf_ringbuf_reserve(&feat_rb, sizeof(*ev), 0);
    if (!ev)
        return;
    ev->ts_ns = now_ns;
    ev->cpu = bpf_get_smp_processor_id();
    ev->pad = 0;
    #pragma unroll
    for (int i = 0; i < ESHIELD_DT_NFEAT; i++)
        ev->f[i] = f[i];
    bpf_ringbuf_submit(ev, 0);
}

static __always_inline void ml_finish_window(struct eshield_stats *st, int pred,
                                             __u64 now_ns, __u8 passive)
{
    if (passive)
        goto reset_win;

    __u32 zero = 0;
    struct global_state *gs = bpf_map_lookup_elem(&global_state_map, &zero);
    __u32 cpu = bpf_get_smp_processor_id() & 63U;
    __u64 mask = 1ULL << cpu;

    if (pred) {
        if (st->state == ESHIELD_STATE_OFF && st->first_active_ns == 0)
            st->first_active_ns = now_ns;
        st->state = ESHIELD_STATE_ACTIVE;
        st->drain_cnt = ESHIELD_DRAIN_WINS;
        if (gs) {
            if (!(gs->cpu_votes & mask))
                __sync_fetch_and_or(&gs->cpu_votes, mask);
            if (gs->state != ESHIELD_STATE_ACTIVE ||
                (now_ns - gs->last_active_ns) > 5000000ULL) {
                gs->state = ESHIELD_STATE_ACTIVE;
                gs->last_active_ns = now_ns;
            }
        }
    } else {
        if (st->state == ESHIELD_STATE_ACTIVE) {
            st->state = ESHIELD_STATE_DRAINING;
            st->drain_cnt = ESHIELD_DRAIN_WINS;
        } else if (st->state == ESHIELD_STATE_DRAINING) {
            if (st->drain_cnt > 1) {
                st->drain_cnt--;
            } else {
                st->state = ESHIELD_STATE_OFF;
                if (gs && (gs->cpu_votes & mask))
                    __sync_fetch_and_and(&gs->cpu_votes, ~mask);
            }
        }
        if (gs && gs->cpu_votes == 0) {
            if (gs->state == ESHIELD_STATE_ACTIVE &&
                (now_ns - gs->last_active_ns) > 100000000ULL)
                gs->state = ESHIELD_STATE_DRAINING;
            else if (gs->state == ESHIELD_STATE_DRAINING &&
                     (now_ns - gs->last_active_ns) > 250000000ULL)
                gs->state = ESHIELD_STATE_OFF;
        }
    }

reset_win:
    st->win_pkts = 0;
    st->win_samples = 0;
    st->win_bytes = 0;
    st->win_hdr_bytes = 0;
    st->win_max_seg = 0;
    st->win_min_seg = 0;
    st->win_initial = 0;
    st->win_short = 0;
    st->win_dcid_sum = 0;
    st->win_scid_sum = 0;
    st->win_cid_cnt = 0;
}

#define DEFINE_ML_TAIL(PROG_NAME, PREDICT_FN) \
SEC("xdp") \
int PROG_NAME(struct xdp_md *ctx) \
{ \
    (void)ctx; \
    __u32 zero = 0; \
    struct eshield_config *cfg = bpf_map_lookup_elem(&config_map, &zero); \
    struct eshield_stats *st = bpf_map_lookup_elem(&stats_map, &zero); \
    if (!cfg || !st) \
        return XDP_PASS; \
    __u64 now_ns = bpf_ktime_get_ns(); \
    __u64 dt_ns = now_ns - st->win_start_ns; \
    if (dt_ns == 0) \
        dt_ns = 1; \
    int pred = 0; \
    if (st->win_samples > 0) { \
        __s64 f[ESHIELD_DT_NFEAT] = {}; \
        ml_extract_features(cfg, st, dt_ns, f); \
        __u64 t0 = bpf_ktime_get_ns(); \
        pred = PREDICT_FN(f); \
        st->ml_ns += bpf_ktime_get_ns() - t0; \
        st->ml_evals++; \
        dump_feat_event(cfg, now_ns, f); \
    } \
    ml_finish_window(st, pred, now_ns, cfg->passive); \
    return (__s32)st->pending_rc; \
}

DEFINE_ML_TAIL(eshield_ml_dt_tail, eshield_dt_predict_xdp)
DEFINE_ML_TAIL(eshield_ml_rf_tail, eshield_rf_predict_xdp)

SEC("xdp")
int eshield_ml_nn_tail(struct xdp_md *ctx)
{
    (void)ctx;
    __u32 zero = 0;
    struct eshield_config *cfg = bpf_map_lookup_elem(&config_map, &zero);
    struct eshield_stats *st = bpf_map_lookup_elem(&stats_map, &zero);
    struct eshield_nn_scratch *sc = bpf_map_lookup_elem(&nn_scratch_map, &zero);
    if (!cfg || !st || !sc)
        return XDP_PASS;
    __u64 now_ns = bpf_ktime_get_ns();
    __u64 dt_ns = now_ns - st->win_start_ns;
    if (dt_ns == 0)
        dt_ns = 1;
    int pred = 0;
    if (st->win_samples > 0) {
        ml_extract_features(cfg, st, dt_ns, sc->f);
        __u64 t0 = bpf_ktime_get_ns();
        pred = eshield_nn_predict_xdp(sc->f, sc);
        st->ml_ns += bpf_ktime_get_ns() - t0;
        st->ml_evals++;
        dump_feat_event(cfg, now_ns, sc->f);
    }
    ml_finish_window(st, pred, now_ns, cfg->passive);
    return (__s32)st->pending_rc;
}

static __always_inline void reactive_ml_record(const struct eshield_config *cfg,
                                               struct eshield_stats *st,
                                               __u32 seg_len, __u32 meta)
{
    if (!cfg || !st || !cfg->on_demand)
        return;
    __u8 is_initial = (__u8)((meta >> 24) & 1U);
    __u8 is_short = (__u8)((meta >> 16) & 1U);
    __u8 dcid_len = (__u8)((meta >> 8) & 0xffU);
    __u8 scid_len = (__u8)(meta & 0xffU);

    if (st->win_pkts == 0)
        st->win_start_ns = bpf_ktime_get_ns();
    st->win_pkts++;

    /* Sample 1 in 8 packets at high rate to avoid per-packet telemetry overhead. */
    if ((st->win_pkts & ESHIELD_SAMPLE_MASK) == 0) {
        st->win_samples++;
        st->win_bytes += seg_len;
        if (seg_len > st->win_max_seg)
            st->win_max_seg = seg_len;
        if (st->win_min_seg == 0 || seg_len < st->win_min_seg)
            st->win_min_seg = seg_len;
        if (is_initial) {
            st->win_initial++;
            st->win_hdr_bytes += 7U + dcid_len + scid_len;
            st->win_dcid_sum += dcid_len;
            st->win_scid_sum += scid_len;
            st->win_cid_cnt++;
        } else if (is_short) {
            st->win_short++;
            st->win_hdr_bytes += 1U + ESHIELD_CID_LEN;
        }
    }
}

static __always_inline void reactive_ml_step(struct xdp_md *ctx,
                                             const struct eshield_config *cfg,
                                             struct eshield_stats *st,
                                             __u32 seg_len, __u32 meta,
                                             int rc)
{
    if (!cfg || !st || !cfg->on_demand)
        return;
    reactive_ml_record(cfg, st, seg_len, meta);
    if (st->win_pkts >= ESHIELD_WIN_PKTS) {
        st->pending_rc = (__u32)rc;
        bpf_tail_call(ctx, &tail_progs, 0);
    }
}

SEC("xdp")
int eshield_quic_xdp(struct xdp_md *ctx)
{
    void *data = (void *)(long)ctx->data;
    void *data_end = (void *)(long)ctx->data_end;

    struct ethhdr *eth = data;
    if ((void *)(eth + 1) > data_end || eth->h_proto != bpf_htons(ETH_P_IP))
        return XDP_PASS;

    struct iphdr *ip = (void *)(eth + 1);
    if ((void *)(ip + 1) > data_end || ip->ihl != 5 || ip->protocol != IPPROTO_UDP)
        return XDP_PASS;

    struct udphdr *udp = (void *)(ip + 1);
    if ((void *)(udp + 1) > data_end)
        return XDP_PASS;

    __u32 zero = 0;
    struct eshield_config *cfg = bpf_map_lookup_elem(&config_map, &zero);
    if (!cfg || udp->dest != bpf_htons(cfg->udp_port))
        return XDP_PASS;

    const struct eshield_keys *keys = get_keys();
    struct eshield_stats *st = bpf_map_lookup_elem(&stats_map, &zero);
    if (!keys || !st)
        return XDP_PASS;

    __u8 *quic = (__u8 *)(udp + 1);
    if ((void *)(quic + 1) > data_end)
        return XDP_DROP;

    __u32 udp_len = (__u32)(data_end - (void *)quic);

    __u8 b0 = quic[0];
    if (!(b0 & 0x80U)) {
        int rc = handle_short_header(cfg, keys, st, quic, data_end);
        reactive_ml_step(ctx, cfg, st, udp_len, (1U << 16), rc);
        return rc;
    }

    /* Long Header: need >= 6 bytes (flags + 4B version + 1B dcid_len) */
    if ((void *)(quic + 6) > data_end)
        return XDP_DROP;

    __u32 version = bpf_ntohl(*(__be32 *)(quic + 1));
    if (version != ESHIELD_QUIC_V1)
        return XDP_PASS;

    /* Only intercept Initial packets (Long Packet Type == 0x0) */
    if ((b0 & 0x30U) != 0x00U)
        return XDP_PASS;

    st->initial_rx++;

    __u8 dcid_len = quic[5];
    if (dcid_len > ESHIELD_MAX_CID_LEN)
        return XDP_DROP;

    __u8 *odcid_ptr = quic + 6;
    __u8 *p = odcid_ptr + dcid_len;
    if ((void *)(p + 1) > data_end)
        return XDP_DROP;

    __u8 scid_len = *p++;
    if (scid_len > ESHIELD_MAX_CID_LEN)
        return XDP_DROP;

    __u8 *scid_ptr = p;
    p += scid_len;
    if ((void *)(p + 1) > data_end)
        return XDP_DROP;

    /* Parse VLQ Token Length */
    __u8 tv0 = *p++;
    __u32 token_len = tv0 & 0x3fU;
    __u8 tv_type = tv0 >> 6;
    if (tv_type == 1) {
        if ((void *)(p + 1) > data_end)
            return XDP_DROP;
        token_len = ((__u32)(tv0 & 0x3fU) << 8) | (*p++);
    } else if (tv_type >= 2) {
        /* Token > 16KB is invalid in a single Initial */
        st->token_invalid++;
        return XDP_DROP;
    }

    __be32 client_ip = ip->saddr;

    struct eshield_token tok = {};
    int has_tok = 0;
    if (token_len == ESHIELD_TOKEN_LEN) {
        if ((void *)(p + ESHIELD_TOKEN_LEN) > data_end) {
            st->token_invalid++;
            return XDP_DROP;
        }
        __builtin_memcpy(&tok, p, sizeof(tok));
        has_tok = 1;
    }

    __u32 ml_meta = (1U << 24) | ((__u32)dcid_len << 8) | (__u32)scid_len;
    __u32 eff_state = cfg->on_demand ? get_eff_state(st) : ESHIELD_STATE_ACTIVE;
    int rc = XDP_PASS;
    if (cfg->on_demand && eff_state == ESHIELD_STATE_OFF) {
        rc = XDP_PASS;
        goto out_ml;
    }

    if (token_len == 0) {
        struct eshield_retry_scratch *rs = bpf_map_lookup_elem(&retry_scratch_map, &zero);
        if (!rs) {
            rc = XDP_PASS;
            goto out_ml;
        }
        rs->cur_epoch = (__u32)(bpf_ktime_get_ns() >> ESHIELD_EPOCH_SHIFT);
        rs->client_ip = client_ip;
        rs->odcid_len = dcid_len;
        rs->client_scid_len = scid_len;
        __u32 quic_off = sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr);
        __builtin_memset(rs->odcid, 0, ESHIELD_MAX_CID_LEN);
        __builtin_memset(rs->client_scid, 0, ESHIELD_MAX_CID_LEN);
        if (dcid_len > 0 && dcid_len <= ESHIELD_MAX_CID_LEN)
            bpf_xdp_load_bytes(ctx, quic_off + 6, rs->odcid, dcid_len);
        if (scid_len > 0 && scid_len <= ESHIELD_MAX_CID_LEN)
            bpf_xdp_load_bytes(ctx, quic_off + 7 + dcid_len, rs->client_scid, scid_len);
        /* Record ML telemetry before tail-calling Retry TX; Retry TX tail will
         * chain into the ML tail program if the window completed. */
        reactive_ml_record(cfg, st, udp_len, ml_meta);
        bpf_tail_call(ctx, &tail_progs, 1);
        return XDP_PASS;
    }

    if (!has_tok) {
        st->token_invalid++;
        rc = XDP_DROP;
        goto out_ml;
    }

    if (tok.client_ip != client_ip || tok.odcid_len > ESHIELD_MAX_CID_LEN) {
        st->token_invalid++;
        rc = XDP_DROP;
        goto out_ml;
    }

    __u32 cur_epoch = (__u32)(bpf_ktime_get_ns() >> ESHIELD_EPOCH_SHIFT);
    __u64 expected = 0;
    if (tok.epoch == cur_epoch) {
        expected = token_mac(keys->k0, keys->k1, &tok);
    } else if (keys->rot_epoch && tok.epoch + 1 == cur_epoch) {
        expected = token_mac(keys->k0_prev, keys->k1_prev, &tok);
    } else {
        st->token_invalid++;
        rc = XDP_DROP;
        goto out_ml;
    }

    if (tok.mac != expected) {
        st->token_invalid++;
        rc = XDP_DROP;
        goto out_ml;
    }

    if (cfg->enable_bloom && bloom_check_and_set(keys->active_bloom, tok.mac)) {
        st->token_replay++;
        rc = XDP_DROP;
        goto out_ml;
    }

    st->token_valid++;
    rc = XDP_PASS;

out_ml:
    reactive_ml_step(ctx, cfg, st, udp_len, ml_meta, rc);
    return rc;
}

char _license[] SEC("license") = "GPL";
