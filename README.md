# eShield

Stateless In-Kernel XDP QUIC / DoQ DDoS Shield.

## Components
- `kmod/eshield_crypto.c`: Per-CPU synchronous AES-NI `gcm(aes)` kfunc (`bpf_xdp_quic_retry_tag`) for RFC 9001 Section 5.8 Retry Integrity Tag computation in `XDP_DRV`.
- `src/eshield_xdp.c`: XDP data plane handling stateless QUIC Retry (`XDP_TX`), Retry Token validation + rotating Bloom filter anti-replay (`XDP_PASS`/`XDP_DROP`), and Short Header `DCID` MAC validation (`XDP_DROP` on forged 1-RTT traffic).
- `src/eshield_user.c`: `libbpf` loader, rotating key/Bloom manager, and per-CPU stats reporter.

## Build
```bash
make kmod   # builds kmod/eshield_crypto.ko
make        # builds bin/eshield
```

## Run
```bash
sudo insmod kmod/eshield_crypto.ko
sudo ./bin/eshield <iface> --port 853 --enforce-cid
```
