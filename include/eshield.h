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

/* Rotating Bloom filter: 65536 * 64 = 4,194,304 bits (512 KB per slot). */
#define ESHIELD_BLOOM_WORDS   65536
#define ESHIELD_BLOOM_BITMASK ((ESHIELD_BLOOM_WORDS * 64U) - 1U)

struct eshield_config {
    __u16 udp_port;       /* Host byte order (e.g. 853 for DoQ, 443 for HTTP/3) */
    __u8  server_id;      /* Embedded in generated Retry SCID */
    __u8  enforce_cid;    /* 1 = drop Short Header packets with invalid DCID MAC */
    __u8  enable_bloom;   /* 1 = enforce one-time Retry Token via rotating Bloom filter */
    __u8  on_demand;      /* 1 = bypass Retry/CID checks until attack_mode == 1 */
    __u8  attack_mode;    /* Controlled by ML detector when on_demand == 1 */
    __u8  pad;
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
    /* Window telemetry for ML on-demand detector */
    __u64 udp_pkts;
    __u64 udp_bytes;
    __u64 hdr_bytes;
    __u64 max_seg_len;
    __u64 min_seg_len;
    __u64 dcid_len_sum;
    __u64 scid_len_sum;
    __u64 cid_samples;
    __u64 short_rx;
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
