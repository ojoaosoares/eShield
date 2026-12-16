#!/usr/bin/env bash
# Collect real 64-packet XDP feature windows on CloudLab (HTTP/3 + DoQ) with zero synthetic samples.
set -euo pipefail

SERVER="amd209"
ATTACKER="amd217"
CLIENTS="amd240 amd212"
SRV_IP="10.10.1.3"
DOQ_PORT=853
H3_PORT=4433
DUR_BEN="${DUR_BEN:-30}"
DUR_ATK="${DUR_ATK:-8}"
QUICHE_BIN="\$HOME/TurboRetry/server/receiver/quiche/quiche/target/release"
SSH_OPTS="-o ConnectTimeout=20 -o ServerAliveInterval=10 -o ServerAliveCountMax=3"
OUT_DIR="ml/datasets"
mkdir -p "$OUT_DIR"

start_server() {
  local proto="$1"
  if [ "$proto" = "h3" ]; then
    ssh $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo systemctl stop knot 2>/dev/null || true; sudo killall -9 knotd lt-knotd doq_server quiche-server eshield afxdp_retry_proxy 2>/dev/null || true; sudo mkdir -p /tmp/eshield_ds; sudo chmod 777 /tmp/eshield_ds; sudo setsid -f ${QUICHE_BIN}/quiche-server --listen ${SRV_IP}:${H3_PORT} --root /tmp/h3_root --cert /tmp/h3_cert.pem --key /tmp/h3_key.pem --no-retry </dev/null >/tmp/eshield_ds/srv_h3.log 2>&1; sleep 0.8"
  else
    ssh $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo systemctl stop knot 2>/dev/null || true; sudo killall -9 knotd lt-knotd doq_server quiche-server eshield afxdp_retry_proxy 2>/dev/null || true; sudo mkdir -p /tmp/eshield_ds /run/knot /usr/local/var/lib/knot; sudo chmod 777 /tmp/eshield_ds; sudo chown -R knot:knot /run/knot /usr/local/var/lib/knot; sudo setsid -f \$HOME/knot-dns/src/knotd -c /etc/knot/knot.conf </dev/null >/tmp/eshield_ds/srv_doq.log 2>&1; sleep 0.8"
  fi
}

collect_point() {
  local proto="$1" scenario="$2" label="$3" dur="$4" cli_thr="$5" cli_hosts="$6" atk_mode="$7" atk_pps="$8"
  local port="$DOQ_PORT"
  [ "$proto" = "h3" ] && port="$H3_PORT"

  local merged="${OUT_DIR}/dataset_${proto}.csv"
  if [ -f "$merged" ] && grep -q "^${proto},${scenario}," "$merged" 2>/dev/null; then
    echo "[${proto}] ${scenario} -> already collected, skipping"
    return 0
  fi

  start_server "$proto"

  local remote_csv="/tmp/eshield_ds/${proto}_${scenario}.csv"
  ssh $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us" \
    "iface=\$(ip -o -4 addr show | awk '/${SRV_IP}/{print \$2; exit}'); sudo ip link set \$iface xdp off 2>/dev/null || true; cd ~/eShield && sudo rm -f $remote_csv && sudo setsid -f ./bin/eshield \$iface --port $port --passive --dump-features $remote_csv </dev/null >/tmp/eshield_ds/es.log 2>&1; sleep 1"

  if [ "$atk_mode" != "none" ]; then
    (timeout $((dur + 30)) ssh $SSH_OPTS "jsoares@${ATTACKER}.utah.cloudlab.us" \
      "cd ~/eShield && ./bin/flood_quic $SRV_IP $port $atk_mode $dur 32 $atk_pps" >/dev/null || true) &
  fi

  if [ "$cli_thr" -gt 0 ]; then
    for h in $cli_hosts; do
      if [ "$proto" = "h3" ]; then
        (timeout $((dur + 30)) ssh $SSH_OPTS "jsoares@${h}.utah.cloudlab.us" \
          "/tmp/h3_bench ${SRV_IP} ${port} ${dur} ${cli_thr} ${cli_thr}" >/dev/null || true) &
      else
        (timeout $((dur + 30)) ssh $SSH_OPTS "jsoares@${h}.utah.cloudlab.us" \
          "/tmp/doq_bench ${SRV_IP} ${port} ${dur} ${cli_thr} ${cli_thr}" >/dev/null || true) &
      fi
    done
  fi
  wait

  local local_raw="${OUT_DIR}/${proto}_${scenario}.raw.csv"
  ssh $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us" \
    "sudo killall -INT eshield 2>/dev/null || true; sleep 0.5" || true
  if ! scp -q $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us:${remote_csv}" "$local_raw"; then
    sleep 2
    scp -q $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us:${remote_csv}" "$local_raw" || return 0
  fi

  local merged="${OUT_DIR}/dataset_${proto}.csv"
  if [ ! -f "$merged" ]; then
    echo "protocol,scenario,label,$(head -n 1 "$local_raw")" > "$merged"
  fi
  tail -n +2 "$local_raw" | awk -v p="$proto" -v s="$scenario" -v l="$label" 'NF>0{print p","s","l","$0}' >> "$merged"
  local nrows
  nrows=$(($(wc -l < "$local_raw") - 1))
  echo "[${proto}] ${scenario} (label=${label}) -> ${nrows} windows"
  rm -f "$local_raw"
}

for P in h3 doq; do
  # Benign windows across low, medium, and peak concurrency
  collect_point "$P" "benign_t2_1c"  0 "$DUR_BEN" 2  "amd240" "none" 0
  collect_point "$P" "benign_t4_2c"  0 "$DUR_BEN" 4  "$CLIENTS" "none" 0
  collect_point "$P" "benign_t8_2c"  0 "$DUR_BEN" 8  "$CLIENTS" "none" 0
  collect_point "$P" "benign_t16_2c" 0 "$DUR_BEN" 16 "$CLIENTS" "none" 0
  collect_point "$P" "benign_t32_2c" 0 "$DUR_BEN" 32 "$CLIENTS" "none" 0

  # Attack windows across modes, rates, pure and mixed with benign clients
  for M in initial bad-token short mixed; do
    for PPS in 100000 500000 1000000 0; do
      collect_point "$P" "${M}_p${PPS}_pure"  1 "$DUR_ATK" 0  ""        "$M" "$PPS"
      collect_point "$P" "${M}_p${PPS}_mixed" 1 "$DUR_ATK" 16 "$CLIENTS" "$M" "$PPS"
    done
  done
done

echo "Dataset collection complete -> ${OUT_DIR}/dataset_h3.csv & ${OUT_DIR}/dataset_doq.csv"
