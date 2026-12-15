/* SPDX-License-Identifier: GPL-2.0 */
#include <linux/bpf.h>
#include <linux/if_ether.h>
#include <linux/ip.h>
#include <linux/in.h>
#include <linux/udp.h>
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_endian.h>

struct {
    __uint(type, BPF_MAP_TYPE_XSKMAP);
    __uint(max_entries, 64);
    __type(key, __u32);
    __type(value, __u32);
} xsks_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, __u16);
} port_map SEC(".maps");

SEC("xdp")
int afxdp_redirect_quic(struct xdp_md *ctx)
{
    void *data = (void *)(long)ctx->data;
    void *data_end = (void *)(long)ctx->data_end;

    struct ethhdr *eth = data;
    if ((void *)(eth + 1) > data_end)
        return XDP_PASS;
    if (eth->h_proto != bpf_htons(ETH_P_IP))
        return XDP_PASS;

    struct iphdr *ip = (void *)(eth + 1);
    if ((void *)(ip + 1) > data_end || ip->ihl < 5 || ip->protocol != IPPROTO_UDP)
        return XDP_PASS;

    struct udphdr *udp = (void *)ip + ((__u32)ip->ihl * 4);
    if ((void *)(udp + 1) > data_end)
        return XDP_PASS;

    __u32 zero = 0;
    __u16 *port = bpf_map_lookup_elem(&port_map, &zero);
    __u16 target = port ? *port : 4433;
    if (udp->dest != bpf_htons(target))
        return XDP_PASS;

    __u8 *quic = (void *)(udp + 1);
    if ((void *)(quic + 5) > data_end)
        return XDP_PASS;

    /* Redirect only QUIC Long Header Initial packets (form=1, type=0) to AF_XDP. */
    if ((quic[0] & 0x80) && ((quic[0] & 0x30) == 0x00))
        return bpf_redirect_map(&xsks_map, ctx->rx_queue_index, XDP_PASS);

    return XDP_PASS;
}

char LICENSE[] SEC("license") = "GPL";
