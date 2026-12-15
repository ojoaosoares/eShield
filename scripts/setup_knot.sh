#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KNOT_DIR="${KNOT_DIR:-$HOME/knot-dns}"

sudo apt-get update -qq
sudo apt-get install -y -qq autoconf automake libtool pkg-config \
    liburcu-dev libgnutls28-dev liblmdb-dev libedit-dev libngtcp2-dev \
    libngtcp2-crypto-gnutls-dev libfstrm-dev libprotobuf-c-dev protobuf-c-compiler libmnl-dev libnghttp2-dev >/dev/null

if [ ! -d "$KNOT_DIR" ]; then
    git clone --depth 1 --branch v3.3.4 https://gitlab.nic.cz/knot/knot-dns.git "$KNOT_DIR"
fi

cd "$KNOT_DIR"
git checkout -- src/libknot/quic/quic.c
git apply "$SCRIPT_DIR/knot_eshield.patch"

if [ ! -f configure ]; then
    autoreconf -if
fi
if [ ! -f Makefile ]; then
    ./configure --enable-quic=embedded --disable-documentation
fi
make -j"$(nproc)" src/knotd
echo "Built patched knotd: $KNOT_DIR/src/knotd"
