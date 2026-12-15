#!/usr/bin/env bash
set -euo pipefail

[ -f "$HOME/.cargo/env" ] && source "$HOME/.cargo/env"
export PATH="$HOME/.cargo/bin:$PATH"

TURBORETRY_QUICHE_DIR="${TURBORETRY_QUICHE_DIR:-$HOME/TurboRetry/server/receiver/quiche}"

if [ ! -d "$TURBORETRY_QUICHE_DIR" ]; then
    echo "Cloning TurboRetry into $HOME/TurboRetry..."
    git clone --depth 1 https://github.com/wjh15/TurboRetry.git "$HOME/TurboRetry" || true
fi

cd "$TURBORETRY_QUICHE_DIR"

if [ ! -d "quiche" ]; then
    echo "Cloning cloudflare/quiche..."
    git clone --recursive https://github.com/cloudflare/quiche.git
fi

cp -f quiche-server.rs quiche/apps/src/bin/quiche-server.rs
cp -f Cargo.toml quiche/apps/Cargo.toml

python3 - <<'PY'
from pathlib import Path
p = Path("quiche/apps/src/bin/quiche-server.rs")
src = p.read_text()
marker = "eShield 37B cooperative token"
if marker not in src:
    target = "fn validate_token<'a>(\n    src: &net::SocketAddr, hdr: &quiche::Header, token: &'a [u8],\n) -> Option<quiche::ConnectionId<'a>> {"
    patch = target + """
    // eShield 37B cooperative token: [epoch(4) | client_ip(4) | odcid_len(1) | odcid(20) | mac(8)]
    if token.len() == 37 && (token[8] as usize) <= 20 {
        let odcidl = token[8] as usize;
        return Some(quiche::ConnectionId::from_ref(&token[9..9 + odcidl]));
    }"""
    assert target in src, "validate_token signature not found in quiche-server.rs"
    src = src.replace(target, patch, 1)
    src = src.replace(
        "if scid.len() != hdr.dcid.len() {",
        "if scid.len() != hdr.dcid.len() && hdr.dcid.len() != 16 {",
    )
    src = src.replace(
        "scid.copy_from_slice(&hdr.dcid);\n                }\n\n                let scid = quiche::ConnectionId::from_vec(scid.to_vec());",
        "if scid.len() == hdr.dcid.len() {\n                        scid.copy_from_slice(&hdr.dcid);\n                    }\n                }\n\n                let scid = if hdr.token.as_ref().map_or(false, |t| t.len() == 37) {\n                    hdr.dcid.clone()\n                } else {\n                    quiche::ConnectionId::from_vec(scid.to_vec())\n                };",
    )
    src = src.replace("setsockopt(sock.as_raw_fd(), TxTime, &config)?;", "setsockopt(sock, TxTime, &config)?;")
    src = src.replace(
        "                    peer_addr\n                );\n            },\n        }",
        "                    peer_addr\n                );\n            },\n            _ => {},\n        }",
    )
    p.write_text(src)
    print("Patched quiche-server.rs with eShield 37B token support and nix/PathEvent fixes.")
else:
    print("quiche-server.rs already patched.")
PY

echo "Building quiche-server and quiche-client (--release)..."
cd quiche
cargo build --release --bin quiche-server --bin quiche-client
strip target/release/quiche-server target/release/quiche-client 2>/dev/null || true

mkdir -p /tmp/h3_root
echo "ok" > /tmp/h3_root/index.html
if [ ! -f /tmp/h3_cert.pem ]; then
    openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 \
        -keyout /tmp/h3_key.pem -out /tmp/h3_cert.pem -days 365 -nodes -subj "/CN=eshield"
fi

echo "Done: $TURBORETRY_QUICHE_DIR/quiche/target/release/quiche-{server,client}"
