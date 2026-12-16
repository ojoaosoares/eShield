/* Definitions shared by eShield XDP and userspace loader. */
#ifndef ESHIELD_H
#define ESHIELD_H

#include <linux/types.h>

#define ESHIELD_QUIC_V1       0x00000001U
#define ESHIELD_MAX_CID_LEN   20
#define ESHIELD_CID_LEN       16
#define ESHIELD_RETRY_TAG_LEN 16
#define ESHIELD_TOKEN_LEN     37
#define ESHIELD_EPOCH_SHIFT   30 /* ~1.07s epochs from CLOCK_MONOTONIC / bpf_ktime_get_ns() */

/* Rotating Counting Bloom filter: 65536 * 8 = 524,288 8-bit counters (512 KB per slot). */
#define ESHIELD_BLOOM_WORDS    65536
#define ESHIELD_BLOOM_BITMASK  ((ESHIELD_BLOOM_WORDS * 64U) - 1U)
#define ESHIELD_BLOOM_SLOTMASK ((ESHIELD_BLOOM_WORDS * 8U) - 1U)
#define ESHIELD_BLOOM_MAX_USES 16U

/* Reactive XDP ML window: 64 packets/window, 1-in-8 packet feature sampling. */
#define ESHIELD_WIN_PKTS      64U
#define ESHIELD_SAMPLE_MASK   7U
#define ESHIELD_DRAIN_WINS    32U

enum eshield_state {
    ESHIELD_STATE_OFF = 0,      /* Normal traffic: zero-RTT XDP_PASS */
    ESHIELD_STATE_ACTIVE = 1,   /* Under attack: emit Retry + Bloom + DCID MAC */
    ESHIELD_STATE_DRAINING = 2, /* Attack ended: stop new Retries, keep validating issued tokens/CIDs */
};

struct eshield_config {
    __u64 rate_thresh_ns; /* Max window duration (ns) for ESHIELD_WIN_PKTS to trigger ML */
    __u16 udp_port;       /* Host byte order (e.g. 853 for DoQ, 443 for HTTP/3) */
    __u8  server_id;      /* Embedded in generated Retry SCID */
    __u8  enforce_cid;    /* 1 = drop Short Header packets with invalid DCID MAC */
    __u8  enable_bloom;   /* 1 = enforce one-time Retry Token via rotating Bloom filter */
    __u8  on_demand;      /* 1 = reactive XDP ML state machine (OFF -> ACTIVE -> DRAINING -> OFF) */
    __u8  dump_features;  /* 1 = emit 64-pkt window features to feat_rb ringbuf */
    __u8  passive;        /* 1 = run ML/telemetry without activating Retry/Drop */
};

struct eshield_feat_event {
    __u64 ts_ns;
    __u32 cpu;
    __u32 pad;
    __s64 f[21];
};

struct eshield_keys {
    __u32 k0;
    __u32 k1;
    __u32 k0_prev;
    __u32 k1_prev;
    __u32 rot_epoch;
    __u32 active_bloom;   /* 0 = bloom_a, 1 = bloom_b */
};

struct eshield_stats {
    __u64 initial_rx;
    __u64 retry_tx;
    __u64 token_valid;
    __u64 token_invalid;
    __u64 token_replay;
    __u64 short_valid;
    __u64 short_dropped;
    __u64 crypto_fail;
    __u64 ml_evals;
    __u64 ml_ns;
    __u64 first_active_ns;
    /* Per-CPU reactive ML window (zero userspace timer) */
    __u64 win_start_ns;
    __u32 win_pkts;
    __u32 win_samples;
    __u64 win_bytes;
    __u64 win_hdr_bytes;
    __u32 win_max_seg;
    __u32 win_min_seg;
    __u32 win_initial;
    __u32 win_short;
    __u32 win_dcid_sum;
    __u32 win_scid_sum;
    __u32 win_cid_cnt;
    __u32 state;          /* enum eshield_state */
    __u32 drain_cnt;
    __u32 pending_rc;
};

struct eshield_token {
    __u32 epoch;
    __u32 client_ip;
    __u8  odcid_len;
    __u8  odcid[ESHIELD_MAX_CID_LEN];
    __u64 mac;
} __attribute__((packed));

struct eshield_cid {
    __u8  server_id;
    __u8  epoch_lsb;
    __u8  nonce[6];
    __u64 mac;
} __attribute__((packed));

static __always_inline __u32 eshield_rol32(__u32 w, __u32 s)
{
    return (w << s) | (w >> (32 - s));
}

#define ESHIELD_SIPROUND(v0, v1, v2, v3) \
    do { \
        (v0) += (v1); (v2) += (v3); \
        (v1) = eshield_rol32((v1), 5); (v3) = eshield_rol32((v3), 8); \
        (v1) ^= (v0); (v3) ^= (v2); \
        (v0) = eshield_rol32((v0), 16); \
        (v2) += (v1); (v0) += (v3); \
        (v1) = eshield_rol32((v1), 13); (v3) = eshield_rol32((v3), 7); \
        (v1) ^= (v2); (v3) ^= (v0); \
        (v2) = eshield_rol32((v2), 16); \
    } while (0)

/* HalfSipHash-2-4 over 4 32-bit words -> 64-bit tag (v1 ^ v3, v0 ^ v2). */
static __always_inline __u64 eshield_siphash64(__u32 k0, __u32 k1,
                                               __u32 m0, __u32 m1,
                                               __u32 m2, __u32 m3)
{
    __u32 v0 = 0x70736575U ^ k0;
    __u32 v1 = 0x6e646f6dU ^ k1;
    __u32 v2 = 0x6e657261U ^ k0;
    __u32 v3 = 0x79746573U ^ k1;

    v3 ^= m0; ESHIELD_SIPROUND(v0, v1, v2, v3); ESHIELD_SIPROUND(v0, v1, v2, v3); v0 ^= m0;
    v3 ^= m1; ESHIELD_SIPROUND(v0, v1, v2, v3); ESHIELD_SIPROUND(v0, v1, v2, v3); v0 ^= m1;
    v3 ^= m2; ESHIELD_SIPROUND(v0, v1, v2, v3); ESHIELD_SIPROUND(v0, v1, v2, v3); v0 ^= m2;
    v3 ^= m3; ESHIELD_SIPROUND(v0, v1, v2, v3); ESHIELD_SIPROUND(v0, v1, v2, v3); v0 ^= m3;

    v3 ^= 0x10000000U;
    ESHIELD_SIPROUND(v0, v1, v2, v3);
    ESHIELD_SIPROUND(v0, v1, v2, v3);
    v0 ^= 0x10000000U;

    v2 ^= 0xffU;
    ESHIELD_SIPROUND(v0, v1, v2, v3);
    ESHIELD_SIPROUND(v0, v1, v2, v3);
    ESHIELD_SIPROUND(v0, v1, v2, v3);
    ESHIELD_SIPROUND(v0, v1, v2, v3);

    return ((__u64)(v0 ^ v2) << 32) | (__u64)(v1 ^ v3);
}

#endif /* ESHIELD_H */
