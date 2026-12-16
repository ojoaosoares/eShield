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
    static __u32 keys[ESHIELD_BLOOM_WORDS];
    static __u64 zeros[ESHIELD_BLOOM_WORDS];
    static int init = 0;
    if (!init) {
        for (__u32 i = 0; i < ESHIELD_BLOOM_WORDS; i++)
            keys[i] = i;
        init = 1;
    }
    __u32 cnt = ESHIELD_BLOOM_WORDS;
    if (bpf_map_update_batch(map_fd, keys, zeros, &cnt, NULL) != 0) {
        __u64 zero = 0;
        for (__u32 i = 0; i < ESHIELD_BLOOM_WORDS; i++)
            bpf_map_update_elem(map_fd, &i, &zero, BPF_ANY);
    }
}

static void print_stats(int map_fd, __u8 on_demand)
{
    int ncpus = libbpf_num_possible_cpus();
    if (ncpus <= 0)
        return;

    struct eshield_stats *vals = calloc((size_t)ncpus, sizeof(*vals));
    if (!vals)
        return;

    __u32 zero = 0;
    struct eshield_stats tot = {};
    __u32 max_state = ESHIELD_STATE_OFF;
    if (bpf_map_lookup_elem(map_fd, &zero, vals) == 0) {
        for (int i = 0; i < ncpus; i++) {
            tot.initial_rx    += vals[i].initial_rx;
            tot.retry_tx      += vals[i].retry_tx;
            tot.token_valid   += vals[i].token_valid;
            tot.token_invalid += vals[i].token_invalid;
            tot.token_replay  += vals[i].token_replay;
            tot.short_valid   += vals[i].short_valid;
            tot.short_dropped += vals[i].short_dropped;
            tot.crypto_fail   += vals[i].crypto_fail;
            tot.ml_evals      += vals[i].ml_evals;
            tot.ml_ns         += vals[i].ml_ns;
            if (vals[i].first_active_ns &&
                (tot.first_active_ns == 0 || vals[i].first_active_ns < tot.first_active_ns))
                tot.first_active_ns = vals[i].first_active_ns;
            if (vals[i].state == ESHIELD_STATE_ACTIVE)
                max_state = ESHIELD_STATE_ACTIVE;
            else if (vals[i].state == ESHIELD_STATE_DRAINING && max_state == ESHIELD_STATE_OFF)
                max_state = ESHIELD_STATE_DRAINING;
        }
    }

    const char *sname = !on_demand ? "ALWAYS_ON" :
                        (max_state == ESHIELD_STATE_ACTIVE ? "ACTIVE" :
                        (max_state == ESHIELD_STATE_DRAINING ? "DRAINING" : "OFF"));
    double ml_avg_ns = tot.ml_evals ? (double)tot.ml_ns / (double)tot.ml_evals : 0.0;

    printf("[eShield stats] state=%s ml_evals=%llu ml_avg_ns=%.1f first_active_ns=%llu "
           "initial_rx=%llu retry_tx=%llu token_valid=%llu token_invalid=%llu "
           "token_replay=%llu short_valid=%llu short_dropped=%llu crypto_fail=%llu\n",
           sname,
           (unsigned long long)tot.ml_evals,
           ml_avg_ns,
           (unsigned long long)tot.first_active_ns,
           (unsigned long long)tot.initial_rx,
           (unsigned long long)tot.retry_tx,
           (unsigned long long)tot.token_valid,
           (unsigned long long)tot.token_invalid,
           (unsigned long long)tot.token_replay,
           (unsigned long long)tot.short_valid,
           (unsigned long long)tot.short_dropped,
           (unsigned long long)tot.crypto_fail);
    fflush(stdout);
    free(vals);
}

static FILE *g_feat_csv = NULL;

static int handle_feat_event(void *ctx, void *data, size_t data_sz)
{
    (void)ctx;
    if (!g_feat_csv || data_sz < sizeof(struct eshield_feat_event))
        return 0;
    const struct eshield_feat_event *ev = data;
    fprintf(g_feat_csv, "%llu,%u", (unsigned long long)ev->ts_ns, ev->cpu);
    for (int i = 0; i < 21; i++)
        fprintf(g_feat_csv, ",%lld", (long long)ev->f[i]);
    fprintf(g_feat_csv, "\n");
    return 0;
}

static void usage(const char *prog)
{
    fprintf(stderr,
            "Usage: %s <iface> [--port N] [--server-id N] [--enforce-cid] "
            "[--no-bloom] [--on-demand] [--passive] [--dump-features path] "
            "[--model dt|rf|nn] [--rate-pps N] [--skb]\n",
            prog);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    const char *ifname = argv[1];
    __u64 rate_pps = 5000;
    const char *ml_model = "dt";
    const char *dump_path = NULL;
    struct eshield_config cfg = {
        .udp_port = 853,
        .server_id = 1,
        .enforce_cid = 0,
        .enable_bloom = 1,
        .on_demand = 0,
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
        } else if (strcmp(argv[i], "--passive") == 0) {
            cfg.on_demand = 1;
            cfg.passive = 1;
        } else if (strcmp(argv[i], "--dump-features") == 0 && i + 1 < argc) {
            dump_path = argv[++i];
            cfg.dump_features = 1;
            cfg.on_demand = 1;
        } else if (strcmp(argv[i], "--model") == 0 && i + 1 < argc) {
            ml_model = argv[++i];
        } else if (strcmp(argv[i], "--rate-pps") == 0 && i + 1 < argc) {
            rate_pps = strtoull(argv[++i], NULL, 10);
            if (rate_pps == 0)
                rate_pps = 1;
        } else if (strcmp(argv[i], "--skb") == 0) {
            xdp_flags = XDP_FLAGS_SKB_MODE;
        } else {
            usage(argv[0]);
            return 1;
        }
    }
    cfg.rate_thresh_ns = ((__u64)ESHIELD_WIN_PKTS * 1000000000ULL) / rate_pps;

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

    int ml_fd = bpf_program__fd(skel->progs.eshield_ml_dt_tail);
    if (strcmp(ml_model, "rf") == 0)
        ml_fd = bpf_program__fd(skel->progs.eshield_ml_rf_tail);
    else if (strcmp(ml_model, "nn") == 0)
        ml_fd = bpf_program__fd(skel->progs.eshield_ml_nn_tail);
    bpf_map_update_elem(bpf_map__fd(skel->maps.tail_progs), &zero, &ml_fd, BPF_ANY);

    __u32 one = 1;
    int retry_fd = bpf_program__fd(skel->progs.eshield_retry_tail);
    bpf_map_update_elem(bpf_map__fd(skel->maps.tail_progs), &one, &retry_fd, BPF_ANY);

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

    printf("eShield attached on %s (%s, udp_port=%u, server_id=%u, enforce_cid=%u, bloom=%u, on_demand=%u, model=%s, rate_pps=%llu)\n",
           ifname, xdp_flags == XDP_FLAGS_DRV_MODE ? "drv" : "skb",
           cfg.udp_port, cfg.server_id, cfg.enforce_cid, cfg.enable_bloom,
           cfg.on_demand, ml_model, (unsigned long long)rate_pps);
    fflush(stdout);

    struct ring_buffer *rb = NULL;
    if (dump_path) {
        g_feat_csv = fopen(dump_path, "w");
        if (!g_feat_csv) {
            perror("fopen dump-features");
            bpf_xdp_detach(ifindex, xdp_flags, NULL);
            eshield_xdp__destroy(skel);
            return 1;
        }
        fprintf(g_feat_csv, "ts_ns,cpu");
        for (int i = 0; i < 21; i++)
            fprintf(g_feat_csv, ",f%d", i);
        fprintf(g_feat_csv, "\n");
        rb = ring_buffer__new(bpf_map__fd(skel->maps.feat_rb), handle_feat_event, NULL, NULL);
        if (!rb) {
            fprintf(stderr, "Failed to create feat_rb ring buffer\n");
            fclose(g_feat_csv);
            bpf_xdp_detach(ifindex, xdp_flags, NULL);
            eshield_xdp__destroy(skel);
            return 1;
        }
    }

    __u32 last_epoch = current_epoch();
    int sec = 0;

    while (running) {
        if (rb) {
            for (int t = 0; t < 10 && running; t++)
                ring_buffer__poll(rb, 100);
        } else {
            sleep(1);
        }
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

        if (sec % 5 == 0)
            if (rb) {
        ring_buffer__poll(rb, 0);
        ring_buffer__free(rb);
    }
    if (g_feat_csv)
        fclose(g_feat_csv);
    print_stats(bpf_map__fd(skel->maps.stats_map), cfg.on_demand);
    }

    if (rb) {
        ring_buffer__poll(rb, 0);
        ring_buffer__free(rb);
    }
    if (g_feat_csv)
        fclose(g_feat_csv);
    print_stats(bpf_map__fd(skel->maps.stats_map), cfg.on_demand);
    bpf_xdp_detach(ifindex, xdp_flags, NULL);
    eshield_xdp__destroy(skel);
    return 0;
}
