// SPDX-License-Identifier: GPL-2.0
/*
 * eshield_crypto.c — Per-CPU synchronous AES-NI GCM kfunc for XDP QUIC Retry.
 *
 * Computes the 16-byte QUIC v1 Retry Integrity Tag (RFC 9001 Section 5.8)
 * directly inside XDP_DRV without sk_buff allocation.
 */

#include <linux/module.h>
#include <linux/bpf.h>
#include <linux/btf.h>
#include <linux/btf_ids.h>
#include <linux/scatterlist.h>
#include <linux/percpu.h>
#include <crypto/aead.h>

#define ESHIELD_GCM_KEY_LEN 16
#define ESHIELD_GCM_IV_LEN  12
#define ESHIELD_GCM_TAG_LEN 16
#define ESHIELD_MAX_AAD_LEN 240

/* RFC 9001 Section 5.8: QUIC v1 Retry Integrity Tag key and nonce. */
static const u8 quic_v1_retry_key[ESHIELD_GCM_KEY_LEN] = {
    0xbe, 0x0c, 0x69, 0x0b, 0x9f, 0x66, 0x57, 0x5a,
    0x1d, 0x76, 0x6b, 0x54, 0xe3, 0x68, 0xc8, 0x4e,
};

static const u8 quic_v1_retry_iv[ESHIELD_GCM_IV_LEN] = {
    0x46, 0x15, 0x99, 0xd3, 0x5d, 0x63, 0x2b, 0xf2,
    0x23, 0x98, 0x25, 0xbb,
};

struct eshield_pcpu_gcm {
    struct crypto_aead *tfm;
    struct aead_request *req;
    u8 buf[ESHIELD_MAX_AAD_LEN + ESHIELD_GCM_TAG_LEN];
};

static DEFINE_PER_CPU(struct eshield_pcpu_gcm, eshield_gcm_pcpu);

__bpf_kfunc_start_defs();

/* Computes the 16-byte QUIC v1 Retry Integrity Tag over `aad` (Retry Pseudo-Packet
 * without the tag) and writes it to `tag_out` (must be >= 16 bytes).
 * Runs in XDP softirq/NAPI context using per-CPU synchronous AES-NI gcm(aes). */
__bpf_kfunc int bpf_xdp_quic_retry_tag(const void *aad, u32 aad__sz,
                                       void *tag_out, u32 tag_out__sz)
{
    struct eshield_pcpu_gcm *pc;
    struct scatterlist sg;
    u8 iv[ESHIELD_GCM_IV_LEN];
    int err;

    if (!aad || !tag_out || aad__sz == 0 || aad__sz > ESHIELD_MAX_AAD_LEN ||
        tag_out__sz < ESHIELD_GCM_TAG_LEN)
        return -EINVAL;

    pc = this_cpu_ptr(&eshield_gcm_pcpu);
    if (unlikely(!pc->tfm || !pc->req))
        return -ENODEV;

    memcpy(pc->buf, aad, aad__sz);
    memset(pc->buf + aad__sz, 0, ESHIELD_GCM_TAG_LEN);
    memcpy(iv, quic_v1_retry_iv, ESHIELD_GCM_IV_LEN);

    sg_init_one(&sg, pc->buf, aad__sz + ESHIELD_GCM_TAG_LEN);
    aead_request_set_tfm(pc->req, pc->tfm);
    aead_request_set_callback(pc->req, 0, NULL, NULL);
    aead_request_set_ad(pc->req, aad__sz);
    aead_request_set_crypt(pc->req, &sg, &sg, 0, iv);

    err = crypto_aead_encrypt(pc->req);
    if (unlikely(err))
        return err;

    memcpy(tag_out, pc->buf + aad__sz, ESHIELD_GCM_TAG_LEN);
    return 0;
}

__bpf_kfunc_end_defs();

BTF_KFUNCS_START(eshield_kfunc_ids)
BTF_ID_FLAGS(func, bpf_xdp_quic_retry_tag)
BTF_KFUNCS_END(eshield_kfunc_ids)

static const struct btf_kfunc_id_set eshield_kfunc_set = {
    .owner = THIS_MODULE,
    .set = &eshield_kfunc_ids,
};

static void free_pcpu_gcm(void)
{
    int cpu;

    for_each_possible_cpu(cpu) {
        struct eshield_pcpu_gcm *pc = per_cpu_ptr(&eshield_gcm_pcpu, cpu);
        if (pc->req) {
            aead_request_free(pc->req);
            pc->req = NULL;
        }
        if (pc->tfm) {
            crypto_free_aead(pc->tfm);
            pc->tfm = NULL;
        }
    }
}

static int __init eshield_crypto_init(void)
{
    int cpu, ret;

    for_each_possible_cpu(cpu) {
        struct eshield_pcpu_gcm *pc = per_cpu_ptr(&eshield_gcm_pcpu, cpu);

        pc->tfm = crypto_alloc_aead("gcm(aes)", 0, CRYPTO_ALG_ASYNC);
        if (IS_ERR(pc->tfm)) {
            ret = PTR_ERR(pc->tfm);
            pc->tfm = NULL;
            pr_err("eshield_crypto: crypto_alloc_aead failed: %d\n", ret);
            goto err_free;
        }

        ret = crypto_aead_setkey(pc->tfm, quic_v1_retry_key, ESHIELD_GCM_KEY_LEN);
        if (ret) {
            pr_err("eshield_crypto: setkey failed: %d\n", ret);
            goto err_free;
        }

        ret = crypto_aead_setauthsize(pc->tfm, ESHIELD_GCM_TAG_LEN);
        if (ret) {
            pr_err("eshield_crypto: setauthsize failed: %d\n", ret);
            goto err_free;
        }

        pc->req = aead_request_alloc(pc->tfm, GFP_KERNEL);
        if (!pc->req) {
            ret = -ENOMEM;
            goto err_free;
        }
    }

    ret = register_btf_kfunc_id_set(BPF_PROG_TYPE_XDP, &eshield_kfunc_set);
    if (ret) {
        pr_err("eshield_crypto: kfunc registration failed: %d\n", ret);
        goto err_free;
    }

    pr_info("eshield_crypto: bpf_xdp_quic_retry_tag kfunc registered (driver=%s)\n",
            crypto_tfm_alg_driver_name(
                crypto_aead_tfm(this_cpu_ptr(&eshield_gcm_pcpu)->tfm)));
    return 0;

err_free:
    free_pcpu_gcm();
    return ret;
}

static void __exit eshield_crypto_exit(void)
{
    free_pcpu_gcm();
}

module_init(eshield_crypto_init);
module_exit(eshield_crypto_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("eShield: Per-CPU AES-128-GCM kfunc for XDP QUIC Retry");
