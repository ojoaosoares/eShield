// SPDX-License-Identifier: GPL-2.0
/* Userspace loader, key/Bloom rotator, and stats reporter for eShield. */

#define _GNU_SOURCE
#include <arpa/inet.h>
#include <bpf/bpf.h>
#include <bpf/libbpf.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/if_link.h>
#include <net/if.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "eshield.h"
#include "eshield_dt.h"
#include "eshield_xdp.skel.h"

static volatile sig_atomic_t running = 1;

static void on_signal(int sig)
{
    (void)sig;
    running = 0;
}

static __u32 current_epoch(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    __u64 ns = (__u64)ts.tv_sec * 1000000000ULL + (__u64)ts.tv_nsec;
    return (__u32)(ns >> ESHIELD_EPOCH_SHIFT);
}

static void rand_keys(__u32 *k0, __u32 *k1)
{
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd >= 0) {
        __u32 buf[2] = {0, 0};
        if (read(fd, buf, sizeof(buf)) == sizeof(buf)) {
            *k0 = buf[0];
            *k1 = buf[1];
            close(fd);
            return;
        }
        close(fd);
    }
    *k0 = (__u32)time(NULL) ^ 0x9e3779b9U;
    *k1 = *k0 ^ 0x85ebca6bU;
}

static void clear_bloom_map(int map_fd)
{
    __u64 zero = 0;
    for (__u32 i = 0; i < ESHIELD_BLOOM_WORDS; i++)
        bpf_map_update_elem(map_fd, &i, &zero, BPF_ANY);
}

static void read_stats(int map_fd, struct eshield_stats *tot)
{
    int ncpus = libbpf_num_possible_cpus();
    if (ncpus <= 0)
        return;

    struct eshield_stats *vals = calloc((size_t)ncpus, sizeof(*vals));
    if (!vals)
        return;

    __u32 zero = 0;
    memset(tot, 0, sizeof(*tot));
    if (bpf_map_lookup_elem(map_fd, &zero, vals) == 0) {
        for (int i = 0; i < ncpus; i++) {
            tot->initial_rx    += vals[i].initial_rx;
            tot->retry_tx      += vals[i].retry_tx;
            tot->token_valid   += vals[i].token_valid;
            tot->token_invalid += vals[i].token_invalid;
            tot->token_replay  += vals[i].token_replay;
            tot->short_valid   += vals[i].short_valid;
            tot->short_dropped += vals[i].short_dropped;
            tot->crypto_fail   += vals[i].crypto_fail;
            tot->udp_pkts      += vals[i].udp_pkts;
            tot->udp_bytes     += vals[i].udp_bytes;
            tot->hdr_bytes     += vals[i].hdr_bytes;
            tot->dcid_len_sum  += vals[i].dcid_len_sum;
            tot->scid_len_sum  += vals[i].scid_len_sum;
            tot->cid_samples   += vals[i].cid_samples;
            tot->short_rx      += vals[i].short_rx;
            if (vals[i].max_seg_len > tot->max_seg_len)
                tot->max_seg_len = vals[i].max_seg_len;
            if (vals[i].min_seg_len &&
                (tot->min_seg_len == 0 || vals[i].min_seg_len < tot->min_seg_len))
                tot->min_seg_len = vals[i].min_seg_len;
        }
    }
    free(vals);
}

static void print_stats(int map_fd, __u8 attack_mode)
{
    struct eshield_stats tot = {};
    read_stats(map_fd, &tot);
    printf("[eShield stats] attack_mode=%u initial_rx=%llu retry_tx=%llu token_valid=%llu "
           "token_invalid=%llu token_replay=%llu short_valid=%llu "
           "short_dropped=%llu crypto_fail=%llu\n",
           attack_mode,
           (unsigned long long)tot.initial_rx,
           (unsigned long long)tot.retry_tx,
           (unsigned long long)tot.token_valid,
           (unsigned long long)tot.token_invalid,
           (unsigned long long)tot.token_replay,
           (unsigned long long)tot.short_valid,
           (unsigned long long)tot.short_dropped,
           (unsigned long long)tot.crypto_fail);
    fflush(stdout);
}

static int eval_ml_window(const struct eshield_stats *prev,
                          const struct eshield_stats *cur,
                          __u16 udp_port)
{
    __u64 dp = cur->udp_pkts - prev->udp_pkts;
    if (dp < 5)
        return 0;
    __u64 db = cur->udp_bytes - prev->udp_bytes;
    __u64 d_init = cur->initial_rx - prev->initial_rx;
    __u64 d_short = cur->short_rx - prev->short_rx;
    __u64 d_hdr = cur->hdr_bytes - prev->hdr_bytes;
    __u64 d_cid = cur->cid_samples - prev->cid_samples;

    float f[ESHIELD_DT_NFEAT] = {};
    f[0] = d_cid ? (float)(cur->dcid_len_sum - prev->dcid_len_sum) / (float)d_cid : 8.0f;
    f[1] = d_cid ? (float)(cur->scid_len_sum - prev->scid_len_sum) / (float)d_cid : 0.0f;
    f[2] = (float)dp;
    f[3] = (float)dp;
    f[4] = 0.0f;
    f[5] = (float)db;
    f[6] = (float)db;
    f[7] = (float)dp;
    f[8] = (float)d_init;
    f[9] = 0.0f;
    f[10] = 0.0f;
    f[11] = (float)d_short;
    f[12] = (float)d_init;
    f[13] = dp ? (float)d_init / (float)dp : 0.0f;
    f[14] = dp ? (float)d_short / (float)dp : 0.0f;
    f[15] = dp ? (float)d_init / (float)dp : 0.0f;
    f[16] = (float)db / (float)dp;
    f[17] = (float)cur->max_seg_len;
    f[18] = (float)cur->min_seg_len;
    f[19] = (float)d_hdr / (float)dp;
    f[20] = (udp_port == 443) ? 1.0f : 0.0f;
    return eshield_dt_predict(f);
}

static void usage(const char *prog)
{
    fprintf(stderr,
            "Usage: %s <iface> [--port N] [--server-id N] [--enforce-cid] "
            "[--no-bloom] [--on-demand] [--skb]\n",
            prog);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    const char *ifname = argv[1];
    struct eshield_config cfg = {
        .udp_port = 853,
        .server_id = 1,
        .enforce_cid = 0,
        .enable_bloom = 1,
        .on_demand = 0,
        .attack_mode = 1,
    };
    __u32 xdp_flags = XDP_FLAGS_DRV_MODE;

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--port") == 0 && i + 1 < argc) {
            cfg.udp_port = (__u16)atoi(argv[++i]);
        } else if (strcmp(argv[i], "--server-id") == 0 && i + 1 < argc) {
            cfg.server_id = (__u8)atoi(argv[++i]);
        } else if (strcmp(argv[i], "--enforce-cid") == 0) {
            cfg.enforce_cid = 1;
        } else if (strcmp(argv[i], "--no-bloom") == 0) {
            cfg.enable_bloom = 0;
        } else if (strcmp(argv[i], "--on-demand") == 0) {
            cfg.on_demand = 1;
            cfg.attack_mode = 0;
        } else if (strcmp(argv[i], "--skb") == 0) {
            xdp_flags = XDP_FLAGS_SKB_MODE;
        } else {
            usage(argv[0]);
            return 1;
        }
    }

    int ifindex = (int)if_nametoindex(ifname);
    if (!ifindex) {
        fprintf(stderr, "Unknown interface: %s\n", ifname);
        return 1;
    }

    struct eshield_xdp *skel = eshield_xdp__open_and_load();
    if (!skel) {
        fprintf(stderr, "Failed to open/load eShield XDP skeleton\n");
        return 1;
    }

    __u32 zero = 0;
    bpf_map_update_elem(bpf_map__fd(skel->maps.config_map), &zero, &cfg, BPF_ANY);

    struct eshield_keys keys = {
        .rot_epoch = 0,
        .active_bloom = 0,
    };
    rand_keys(&keys.k0, &keys.k1);
    __u32 slot = 0;
    bpf_map_update_elem(bpf_map__fd(skel->maps.keys_map), &slot, &keys, BPF_ANY);
    bpf_map_update_elem(bpf_map__fd(skel->maps.active_key_slot), &zero, &slot, BPF_ANY);

    int prog_fd = bpf_program__fd(skel->progs.eshield_quic_xdp);
    if (bpf_xdp_attach(ifindex, prog_fd, xdp_flags, NULL) < 0) {
        if (xdp_flags == XDP_FLAGS_DRV_MODE) {
            xdp_flags = XDP_FLAGS_SKB_MODE;
            if (bpf_xdp_attach(ifindex, prog_fd, xdp_flags, NULL) < 0) {
                perror("bpf_xdp_attach");
                eshield_xdp__destroy(skel);
                return 1;
            }
        } else {
            perror("bpf_xdp_attach");
            eshield_xdp__destroy(skel);
            return 1;
        }
    }

    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);

    printf("eShield attached on %s (%s, udp_port=%u, server_id=%u, enforce_cid=%u, bloom=%u, on_demand=%u)\n",
           ifname, xdp_flags == XDP_FLAGS_DRV_MODE ? "drv" : "skb",
           cfg.udp_port, cfg.server_id, cfg.enforce_cid, cfg.enable_bloom, cfg.on_demand);
    fflush(stdout);

    __u32 last_epoch = current_epoch();
    int sec = 0, cooldown = 0;
    struct eshield_stats prev_st = {};
    read_stats(bpf_map__fd(skel->maps.stats_map), &prev_st);

    while (running) {
        sleep(1);
        sec++;
        __u32 ep = current_epoch();
        if (ep != last_epoch) {
            __u32 next_slot = slot ^ 1U;
            struct eshield_keys next = {
                .k0_prev = keys.k0,
                .k1_prev = keys.k1,
                .rot_epoch = ep,
                .active_bloom = keys.active_bloom ^ 1U,
            };
            rand_keys(&next.k0, &next.k1);

            /* Clear newly active Bloom map before publishing, or clear old one. */
            clear_bloom_map(next.active_bloom ?
                            bpf_map__fd(skel->maps.bloom_b) :
                            bpf_map__fd(skel->maps.bloom_a));

            bpf_map_update_elem(bpf_map__fd(skel->maps.keys_map), &next_slot, &next, BPF_ANY);
            bpf_map_update_elem(bpf_map__fd(skel->maps.active_key_slot), &zero, &next_slot, BPF_ANY);

            keys = next;
            slot = next_slot;
            last_epoch = ep;
        }

        if (cfg.on_demand) {
            struct eshield_stats cur_st = {};
            read_stats(bpf_map__fd(skel->maps.stats_map), &cur_st);
            int pred = eval_ml_window(&prev_st, &cur_st, cfg.udp_port);
            prev_st = cur_st;
            if (pred) {
                cooldown = 5;
                if (!cfg.attack_mode) {
                    cfg.attack_mode = 1;
                    bpf_map_update_elem(bpf_map__fd(skel->maps.config_map), &zero, &cfg, BPF_ANY);
                    printf("[eShield ML] attack detected -> attack_mode=1\n");
                }
            } else if (cooldown > 0) {
                cooldown--;
                if (cooldown == 0 && cfg.attack_mode) {
                    cfg.attack_mode = 0;
                    bpf_map_update_elem(bpf_map__fd(skel->maps.config_map), &zero, &cfg, BPF_ANY);
                    printf("[eShield ML] traffic normal -> attack_mode=0\n");
                }
            }
        }

        if (sec % 5 == 0)
            print_stats(bpf_map__fd(skel->maps.stats_map), cfg.attack_mode);
    }

    print_stats(bpf_map__fd(skel->maps.stats_map), cfg.attack_mode);
    bpf_xdp_detach(ifindex, xdp_flags, NULL);
    eshield_xdp__destroy(skel);
    return 0;
}
