#!/usr/bin/env bash
# Local veth namespace test for eShield (requires root / sudo).
set -euo pipefail

cd "$(dirname "$0")/.."

if [ "$(id -u)" -ne 0 ]; then
  echo "Run as root: sudo bash tests/test_veth.sh"
  exit 1
fi

NS_SRV="ns_eshield_srv"
NS_CLI="ns_eshield_cli"
VETH_SRV="veth_es_srv"
VETH_CLI="veth_es_cli"
ESHIELD_PID=""

cleanup() {
  if [ -n "$ESHIELD_PID" ]; then
    kill -INT "$ESHIELD_PID" 2>/dev/null || true
    wait "$ESHIELD_PID" 2>/dev/null || true
  fi
  ip netns del "$NS_SRV" 2>/dev/null || true
  ip netns del "$NS_CLI" 2>/dev/null || true
  ip link del "$VETH_SRV" 2>/dev/null || true
}
trap cleanup EXIT

make -C kmod >/dev/null
make -j"$(nproc)" >/dev/null

rmmod eshield_crypto 2>/dev/null || true
insmod kmod/eshield_crypto.ko

ip netns add "$NS_SRV"
ip netns add "$NS_CLI"
ip link add "$VETH_SRV" type veth peer name "$VETH_CLI"
ip link set "$VETH_SRV" netns "$NS_SRV"
ip link set "$VETH_CLI" netns "$NS_CLI"

ip netns exec "$NS_SRV" ip addr add 10.200.1.1/24 dev "$VETH_SRV"
ip netns exec "$NS_SRV" ip link set lo up
ip netns exec "$NS_SRV" ip link set "$VETH_SRV" up
ip netns exec "$NS_SRV" ethtool -K "$VETH_SRV" tx off rx off >/dev/null 2>&1 || true

ip netns exec "$NS_CLI" ip addr add 10.200.1.2/24 dev "$VETH_CLI"
ip netns exec "$NS_CLI" ip link set lo up
ip netns exec "$NS_CLI" ip link set "$VETH_CLI" up
ip netns exec "$NS_CLI" ethtool -K "$VETH_CLI" tx off rx off >/dev/null 2>&1 || true

ip netns exec "$NS_SRV" ./bin/eshield "$VETH_SRV" --port 853 --enforce-cid --skb >/tmp/eshield_veth.log 2>&1 &
ESHIELD_PID=$!
sleep 1

ip netns exec "$NS_SRV" python3 - <<'PY'
import os, socket, subprocess, time
from tests.quic_pkt_test import build_initial, verify_retry_packet, SERVER_IP, CLIENT_IP, PORT

srv = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
srv.bind((SERVER_IP, PORT))
srv.settimeout(0.2)

odcid = os.urandom(8)
scid = os.urandom(4)

def run_cli(pkt_hex, expect_reply=False):
    code = f"""
import socket
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.bind(("{CLIENT_IP}", 40001))
s.settimeout(2.0)
s.sendto(bytes.fromhex("{pkt_hex}"), ("{SERVER_IP}", {PORT}))
if {expect_reply}:
    d, _ = s.recvfrom(2048)
    print(d.hex())
"""
    out = subprocess.check_output(["ip", "netns", "exec", "ns_eshield_cli", "python3", "-c", code])
    return bytes.fromhex(out.decode().strip()) if expect_reply else b""

def drain_srv():
    pkts = []
    time.sleep(0.15)
    while True:
        try:
            d, _ = srv.recvfrom(2048)
            pkts.append(d)
        except socket.timeout:
            break
    return pkts

# 1. Initial #1 -> XDP_TX Retry
retry = run_cli(build_initial(odcid, scid, b"").hex(), expect_reply=True)
srv_scid, token = verify_retry_packet(retry, odcid, scid)
assert len(drain_srv()) == 0
print("[PASS] Test 1: Initial #1 -> XDP_TX Retry + valid RFC 9001 AES-128-GCM tag")

# 2. Initial #2 -> XDP_PASS
init2 = build_initial(srv_scid, scid, token)
run_cli(init2.hex())
n2 = len(drain_srv())
assert n2 == 1, f"Expected 1 packet on Initial #2, got {n2}"
print("[PASS] Test 2: Initial #2 (valid token) -> XDP_PASS")

# 3. Token replay -> XDP_DROP
run_cli(init2.hex())
n3 = len(drain_srv())
assert n3 == 0, f"Expected 0 packets on replay, got {n3}"
print("[PASS] Test 3: Initial #2 replay -> XDP_DROP (Bloom filter)")

# 4. Forged Short Header -> XDP_DROP
run_cli((b"\x40" + os.urandom(16) + b"\x00" * 32).hex())
n4 = len(drain_srv())
assert n4 == 0, f"Expected 0 packets on forged Short Header, got {n4}"
print("[PASS] Test 4: Forged Short Header -> XDP_DROP")

# 5. Valid Short Header -> XDP_PASS
run_cli((b"\x40" + srv_scid + b"\x00" * 32).hex())
n5 = len(drain_srv())
assert n5 == 1, f"Expected 1 packet on valid Short Header, got {n5}"
print("[PASS] Test 5: Valid Short Header (DCID MAC) -> XDP_PASS")
print("ALL 5 ESHIELD TESTS PASSED!")
PY

kill -INT "$ESHIELD_PID"
wait "$ESHIELD_PID" || true
ESHIELD_PID=""
cat /tmp/eshield_veth.log
