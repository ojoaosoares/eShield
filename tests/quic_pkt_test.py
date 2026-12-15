#!/usr/bin/env python3
"""End-to-end QUIC packet verifier for eShield veth test."""

import os
import socket
import struct
import sys
import threading
import time
from cryptography.hazmat.primitives.ciphers.aead import AESGCM

# RFC 9001 Section 5.8 QUIC v1 Retry Integrity Tag key and nonce
RETRY_KEY = bytes.fromhex("be0c690b9f66575a1d766b54e368c84e")
RETRY_NONCE = bytes.fromhex("461599d35d632bf2239825bb")

SERVER_IP = "10.200.1.1"
CLIENT_IP = "10.200.1.2"
PORT = 853


def build_initial(dcid: bytes, scid: bytes, token: bytes = b"") -> bytes:
    hdr = bytearray()
    hdr.append(0xC0)  # Long Header, Type=0 (Initial)
    hdr.extend(struct.pack("!I", 1))  # QUIC v1
    hdr.append(len(dcid))
    hdr.extend(dcid)
    hdr.append(len(scid))
    hdr.extend(scid)
    # 1-byte VLQ token length (valid for len < 64)
    hdr.append(len(token))
    hdr.extend(token)
    # 2-byte VLQ length + dummy payload padded to 1200 bytes
    rem = max(64, 1200 - len(hdr) - 2)
    hdr.extend(struct.pack("!H", 0x4000 | rem))
    hdr.extend(b"\x00" * rem)
    return bytes(hdr)


def verify_retry_packet(pkt: bytes, odcid: bytes, expected_scid: bytes):
    assert len(pkt) > 1 + 4 + 1 + 1 + 16, f"Retry too short: {len(pkt)}"
    b0 = pkt[0]
    assert (b0 & 0xF0) == 0xF0, f"Not Retry header: 0x{b0:02x}"
    ver = struct.unpack("!I", pkt[1:5])[0]
    assert ver == 1, f"Bad QUIC version: {ver}"

    p = 5
    dcid_len = pkt[p]
    p += 1
    dcid = pkt[p : p + dcid_len]
    p += dcid_len
    assert dcid == expected_scid, f"Retry DCID mismatch: {dcid.hex()} != {expected_scid.hex()}"

    scid_len = pkt[p]
    p += 1
    scid = pkt[p : p + scid_len]
    p += scid_len
    assert scid_len == 16, f"Expected 16B eShield SCID, got {scid_len}"

    retry_no_tag = pkt[:-16]
    tag = pkt[-16:]
    token = pkt[p:-16]
    assert len(token) == 37, f"Expected 37B Retry Token, got {len(token)}"

    # RFC 9001 §5.8 Retry Pseudo-Packet = [odcid_len | odcid | retry_no_tag]
    pseudo = bytes([len(odcid)]) + odcid + retry_no_tag
    aes = AESGCM(RETRY_KEY)
    expected_tag = aes.encrypt(RETRY_NONCE, b"", pseudo)
    assert tag == expected_tag, f"AES-128-GCM tag mismatch! got={tag.hex()} exp={expected_tag.hex()}"
    return scid, token


def main():
    received = []
    stop = threading.Event()

    srv = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    srv.bind((SERVER_IP, PORT))
    srv.settimeout(0.2)

    def srv_loop():
        while not stop.is_set():
            try:
                data, _ = srv.recvfrom(2048)
                received.append(data)
            except socket.timeout:
                continue

    t = threading.Thread(target=srv_loop, daemon=True)
    t.start()

    cli = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    cli.bind((CLIENT_IP, 40001))
    cli.settimeout(2.0)

    odcid = os.urandom(8)
    client_scid = os.urandom(4)

    # 1. Initial #1 (no token) -> expect XDP_TX Retry (0 packets reach server)
    cli.sendto(build_initial(odcid, client_scid, b""), (SERVER_IP, PORT))
    retry_pkt, _ = cli.recvfrom(2048)
    srv_scid, token = verify_retry_packet(retry_pkt, odcid, client_scid)
    assert len(received) == 0, f"Initial #1 leaked to server ({len(received)})"
    print("[PASS] Test 1: Initial #1 -> XDP_TX Retry + valid RFC 9001 AES-128-GCM tag")

    # 2. Initial #2 (valid token) -> expect XDP_PASS to server
    init2 = build_initial(srv_scid, client_scid, token)
    cli.sendto(init2, (SERVER_IP, PORT))
    time.sleep(0.2)
    assert len(received) == 1, f"Initial #2 did not reach server ({len(received)})"
    print("[PASS] Test 2: Initial #2 (valid token) -> XDP_PASS")

    # 3. Token replay -> expect XDP_DROP via Bloom filter
    cli.sendto(init2, (SERVER_IP, PORT))
    time.sleep(0.2)
    assert len(received) == 1, f"Token replay was not dropped! count={len(received)}"
    print("[PASS] Test 3: Initial #2 replay -> XDP_DROP (Bloom filter)")

    # 4. Forged Short Header -> expect XDP_DROP
    forged_short = b"\x40" + os.urandom(16) + b"\x00" * 32
    cli.sendto(forged_short, (SERVER_IP, PORT))
    time.sleep(0.2)
    assert len(received) == 1, f"Forged Short Header was not dropped! count={len(received)}"
    print("[PASS] Test 4: Forged Short Header -> XDP_DROP")

    # 5. Valid Short Header (with authenticated DCID = srv_scid) -> expect XDP_PASS
    valid_short = b"\x40" + srv_scid + b"\x00" * 32
    cli.sendto(valid_short, (SERVER_IP, PORT))
    time.sleep(0.2)
    assert len(received) == 2, f"Valid Short Header did not reach server! count={len(received)}"
    print("[PASS] Test 5: Valid Short Header (DCID MAC) -> XDP_PASS")

    stop.set()
    t.join()
    cli.close()
    srv.close()
    print("ALL 5 ESHIELD TESTS PASSED!")


if __name__ == "__main__":
    main()
