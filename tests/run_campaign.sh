#!/usr/bin/env bash
# Fast CloudLab evaluation campaign for eShield (3 reps x 15s).
# Nodes:
#   server:   amd209 (10.10.1.3)
#   attacker: amd217 (10.10.1.11)
#   clients:  amd240 (10.10.1.10), amd212 (10.10.1.12)
set -euo pipefail

mkdir -p results
CSV="results/cloudlab_campaign.csv"
SERVER="amd209"
ATTACKER="amd217"
CLIENTS="amd240 amd212"
SRV_IP="10.10.1.3"
PORT=853
H3_PORT=4433
REPS="${REPS:-3}"
DUR="${DUR:-15}"
QUICHE_BIN="\$HOME/TurboRetry/server/receiver/quiche/quiche/target/release"
SSH_OPTS="-o ConnectTimeout=20 -o ServerAliveInterval=10 -o ServerAliveCountMax=3 -o ControlMaster=auto -o ControlPath=/tmp/eshield_ssh_%h -o ControlPersist=120"

if [ ! -f "$CSV" ]; then
  echo "exp,defense,model,attack,cores,rep,client_qps,p50_ms,p95_ms,atk_pps,cpu_pct,state,ml_evals,ml_avg_ns,retry_tx,token_valid,token_invalid,token_replay,short_dropped" > "$CSV"
fi

deploy_all() {
  echo "=== Deploying eShield + doq_server + afxdp_retry_proxy + quiche to $SERVER, $ATTACKER, $CLIENTS ==="
  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "sudo killall eshield doq_server afxdp_retry_proxy quiche-server knotd 2>/dev/null || true; iface=\$(ip -o -4 addr show | awk '/${SRV_IP}/{print \$2; exit}'); [ -n \"\$iface\" ] && sudo ip link set \$iface xdp off 2>/dev/null || true; sudo rm -rf /tmp/eshield_run && sudo mkdir -p /tmp/eshield_run /run/knot /usr/local/var/lib/knot && sudo chmod 777 /tmp/eshield_run && sudo chown -R knot:knot /run/knot /usr/local/var/lib/knot; rm -rf ~/eShield && git clone --depth 1 https://github.com/ojoaosoares/eShield.git ~/eShield && cd ~/eShield && make kmod && make -j\$(nproc) && gcc -O2 -Wall -Wextra -pthread backend/doq_server.c -o bin/doq_server -lngtcp2 -lngtcp2_crypto_gnutls -lgnutls && gcc -O2 -Wall -Wextra -pthread tests/doq_bench.c -o bin/doq_bench -lngtcp2 -lngtcp2_crypto_gnutls -lgnutls && openssl ecparam -name prime256v1 -genkey -noout -out /tmp/eshield_run/doq_key.pem && openssl req -new -x509 -key /tmp/eshield_run/doq_key.pem -out /tmp/eshield_run/doq_cert.pem -days 365 -subj '/CN=${SRV_IP}' 2>/dev/null && sudo rmmod eshield_crypto 2>/dev/null || true; if [ ! -d /sys/module/eshield_crypto ]; then sudo insmod kmod/eshield_crypto.ko; fi; if [ ! -x ~/TurboRetry/server/receiver/quiche/quiche/target/release/h3_bench ]; then bash ~/eShield/scripts/setup_quiche.sh; fi; if [ ! -x ~/knot-dns/src/knotd ]; then bash ~/eShield/scripts/setup_knot.sh; fi"
  ssh -o ConnectTimeout=20 "jsoares@${ATTACKER}.utah.cloudlab.us" \
    "rm -rf ~/eShield && git clone --depth 1 https://github.com/ojoaosoares/eShield.git ~/eShield && cd ~/eShield && mkdir -p bin && gcc -O2 -pthread tests/flood_quic.c -o bin/flood_quic"
  for h in $CLIENTS; do
    scp -3 -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us:~/TurboRetry/server/receiver/quiche/quiche/target/release/h3_bench" "jsoares@${h}.utah.cloudlab.us:/tmp/h3_bench"
    scp -3 -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us:~/eShield/bin/doq_bench" "jsoares@${h}.utah.cloudlab.us:/tmp/doq_bench"
  done
}

setup_knot_doq() {
  local mode="$1" # udp or afxdp
  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" "sudo bash -s" <<EOF
killall -9 doq_server knotd lt-knotd 2>/dev/null || true
sleep 0.5
cat >/etc/knot/knot.conf <<KCFG
server:
    rundir: "/run/knot"
    user: knot:knot
    listen-quic: ${SRV_IP}@${PORT}
$( [ "$mode" = "afxdp" ] && echo "
xdp:
    listen: ${SRV_IP}@${PORT}
    quic: on" )

zone:
  - domain: example.com
    storage: "/var/lib/knot"
    file: "example.com.zone"
KCFG
printf "example.com. 3600 IN SOA ns1.example.com. admin.example.com. 1 3600 600 86400 300\nexample.com. 3600 IN NS ns1.example.com.\nns1.example.com. 3600 IN A ${SRV_IP}\nwww.example.com. 3600 IN A ${SRV_IP}\n" > /var/lib/knot/example.com.zone
chown knot:knot /var/lib/knot/example.com.zone
if [ "$mode" = "afxdp" ]; then
  systemctl stop knot 2>/dev/null || true
  killall knotd 2>/dev/null || true
  setsid -f knotd -c /etc/knot/knot.conf </dev/null >/tmp/eshield_run/knot_afxdp.log 2>&1
  sleep 1
  pgrep -x knotd >/dev/null
else
  killall knotd 2>/dev/null || true
  systemctl restart knot
fi
EOF
}

run_point() {
  local exp="$1" def="$2" model="$3" atk="$4" cores="$5" rep="$6"
  local target_port="$PORT" is_h3=0
  if [[ "$def" == *quiche* ]]; then
    target_port="$H3_PORT"
    is_h3=1
  fi

  local iface
  iface=$(ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "ip -o -4 addr show | awk '/${SRV_IP}/{print \$2; exit}'")

  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "sudo ethtool -L $iface combined $cores 2>/dev/null || true; sudo killall eshield afxdp_retry_proxy quiche-server 2>/dev/null || true; sudo ip link set $iface xdp off 2>/dev/null || true"

  if [ "$is_h3" -eq 1 ]; then
    local qflags=""
    [ "$def" = "quiche_no_retry" ] && qflags="--no-retry"
    ssh $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo systemctl stop knot 2>/dev/null || true; sudo killall knotd doq_server 2>/dev/null || true; sudo setsid -f ${QUICHE_BIN}/quiche-server --listen ${SRV_IP}:${target_port} --root /tmp/h3_root --cert /tmp/h3_cert.pem --key /tmp/h3_key.pem $qflags </dev/null >/tmp/eshield_run/quiche.log 2>&1; sleep 0.5"
  elif [[ "$def" == eshield_knot_* ]] || [[ "$def" == afxdp_knot_* ]]; then
    ssh $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo systemctl stop knot 2>/dev/null || true; sudo killall knotd lt-knotd doq_server 2>/dev/null || true; sudo rm -f /tmp/eshield_run/knot_patched.log; sudo mkdir -p /run/knot /usr/local/var/lib/knot && sudo chown -R knot:knot /run/knot /usr/local/var/lib/knot && KNOT_BIN=\$HOME/knot-dns/src/knotd; sudo setsid -f \$KNOT_BIN -c /etc/knot/knot.conf </dev/null >/tmp/eshield_run/knot_patched.log 2>&1; sleep 0.8"
  elif [[ "$def" == eshield_* ]] || [ "$def" = "doq_native" ]; then
    ssh $SSH_OPTS "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo systemctl stop knot 2>/dev/null || true; sudo killall knotd doq_server 2>/dev/null || true; cd ~/eShield && sudo setsid -f ./bin/doq_server ${SRV_IP} ${target_port} /tmp/eshield_run/doq_cert.pem /tmp/eshield_run/doq_key.pem </dev/null >/tmp/eshield_run/doq.log 2>&1; sleep 0.5"
  fi

  if [[ "$def" == afxdp_* ]]; then
    ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
      "cd ~/eShield && sudo setsid -f ./bin/afxdp_retry_proxy $iface --port $target_port --queues $cores </dev/null >/tmp/eshield_run/afxdp.log 2>&1; sleep 1"
  elif [[ "$def" == eshield_* ]]; then
    local flags="--port $target_port"
    if [ "$atk" = "short" ]; then
      flags="$flags --enforce-cid"
    fi
    if [[ "$def" == *_ondemand ]] || [ "$def" = "eshield_on_demand" ]; then
      flags="$flags --on-demand --model $model --rate-pps 100000"
    fi
    ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
      "cd ~/eShield && sudo setsid -f ./bin/eshield $iface $flags </dev/null >/tmp/eshield_run/es.log 2>&1; sleep 1"
  fi

  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "awk '/^cpu /{print \$2+\$3+\$4+\$5+\$6+\$7+\$8, \$5+\$6}' /proc/stat > /tmp/cpu0"

  local atk_tmp
  atk_tmp=$(mktemp)
  if [ "$atk" != "none" ]; then
    (timeout $((DUR + 45)) ssh $SSH_OPTS "jsoares@${ATTACKER}.utah.cloudlab.us" \
      "cd ~/eShield && ./bin/flood_quic $SRV_IP $target_port $atk $DUR 32" > "$atk_tmp" || true) &
  fi

  local cli_tmp
  cli_tmp=$(mktemp)
  for h in $CLIENTS; do
    if [ "$is_h3" -eq 1 ]; then
      (timeout $((DUR + 45)) ssh $SSH_OPTS "jsoares@${h}.utah.cloudlab.us" \
        "/tmp/h3_bench ${SRV_IP} ${target_port} ${DUR} 16 16" >> "$cli_tmp" || true) &
    else
      (timeout $((DUR + 45)) ssh $SSH_OPTS "jsoares@${h}.utah.cloudlab.us" \
        "/tmp/doq_bench ${SRV_IP} ${target_port} ${DUR} 16 16" >> "$cli_tmp" || true) &
    fi
  done
  wait

  local qps p50_ms p95_ms atk_pps cpu_pct es_stats
  qps=$(awk '{for(i=1;i<=NF;i++) if($i~/^qps=/) {split($i,a,"="); s+=a[2]}} END{printf "%.1f", s+0}' "$cli_tmp")
  p50_ms=$(awk '{for(i=1;i<=NF;i++) if($i~/^p50_ms=/) {split($i,a,"="); s+=a[2]; n++}} END{printf "%.2f", n?s/n:0}' "$cli_tmp")
  p95_ms=$(awk '{for(i=1;i<=NF;i++) if($i~/^p95_ms=/) {split($i,a,"="); s+=a[2]; n++}} END{printf "%.2f", n?s/n:0}' "$cli_tmp")
  atk_pps=$(awk -F'pps=' 'NF>1{print $2+0}' "$atk_tmp" 2>/dev/null || echo 0)
  [ -z "$atk_pps" ] && atk_pps=0
  rm -f "$cli_tmp" "$atk_tmp"

  cpu_pct=$(ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "read t0 i0 < /tmp/cpu0; read _ u n s i io irq sirq _ < /proc/stat; t1=\$((u+n+s+i+io+irq+sirq)); i1=\$((i+io)); dt=\$((t1-t0)); di=\$((i1-i0)); if [ \$dt -gt 0 ]; then awk \"BEGIN{printf \\\"%.2f\\\", 100.0*(\$dt-\$di)/\$dt}\"; else echo 0; fi")

  if [[ "$def" == eshield_* ]]; then
    es_stats=$(ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo killall -INT eshield 2>/dev/null || true; sleep 0.5; grep '\[eShield stats\]' /tmp/eshield_run/es.log | tail -n 1 | awk '{for(i=1;i<=NF;i++){split(\$i,a,\"=\"); m[a[1]]=a[2]}} END{printf \"%s,%s,%s,%s,%s,%s,%s,%s\", m[\"state\"],m[\"ml_evals\"],m[\"ml_avg_ns\"],m[\"retry_tx\"],m[\"token_valid\"],m[\"token_invalid\"],m[\"token_replay\"],m[\"short_dropped\"]}'")
  elif [[ "$def" == afxdp_* ]]; then
    es_stats=$(ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo killall -INT afxdp_retry_proxy 2>/dev/null || true; sleep 0.5; grep '\[AF_XDP stats\]' /tmp/eshield_run/afxdp.log | tail -n 1 | awk '{for(i=1;i<=NF;i++){split(\$i,a,\"=\"); m[a[1]]=a[2]}} END{printf \"AFXDP,0,0,%s,%s,%s,0,0\", m[\"retry_tx\"],m[\"token_valid\"],m[\"token_invalid\"]}'")
  else
    es_stats="N/A,0,0,0,0,0,0,0"
  fi

  echo "$exp,$def,$model,$atk,$cores,$rep,$qps,$p50_ms,$p95_ms,$atk_pps,$cpu_pct,$es_stats" >> "$CSV"
}

if [ "${SKIP_DEPLOY:-0}" -eq 0 ]; then
  deploy_all
fi

STAGE="${CAMPAIGN_STAGE:-all}"

if [ "$STAGE" = "all" ] || [ "$STAGE" = "e1_e2" ]; then
  # E1 & E2: Knot UDP vs DoQ Native vs eShield always-on vs eShield on-demand
  for R in $(seq 1 $REPS); do
    for A in none initial bad-token short; do
      setup_knot_doq udp
      run_point "E1_E2" "knot_udp" "none" "$A" "16" "$R"
      run_point "E1_E2" "doq_native" "none" "$A" "16" "$R"
      run_point "E1_E2" "eshield_always_on" "none" "$A" "16" "$R"
      run_point "E1_E2" "eshield_on_demand" "dt" "$A" "16" "$R"
    done
  done
fi

if [ "$STAGE" = "all" ] || [ "$STAGE" = "post_e1_e2" ]; then
  if setup_knot_doq afxdp; then
    for R in $(seq 1 $REPS); do
      for A in none initial bad-token short; do
        run_point "E1_E2_afxdp" "knot_afxdp" "none" "$A" "16" "$R"
      done
    done
  else
    echo "WARN: knot_afxdp failed to start; skipping E1_E2_afxdp" >&2
  fi

  # E4: Model comparison under attack (dt vs rf vs nn)
  for M in dt rf nn; do
    for R in $(seq 1 $REPS); do
      run_point "E4_models" "eshield_on_demand" "$M" "initial" "16" "$R"
    done
  done

  # E5: Multicore kfunc scaling (1, 2, 4, 8, 16)
  for C in 1 2 4 8 16; do
    for R in $(seq 1 $REPS); do
      run_point "E5_scaling" "eshield_always_on" "none" "initial" "$C" "$R"
    done
  done

  # E6: HTTP/3 quiche baselines (quiche --no-retry, quiche userspace Retry, AF_XDP Retry, eShield+quiche)
  for R in $(seq 1 $REPS); do
    for A in none initial bad-token short; do
      run_point "E6_h3" "quiche_no_retry" "none" "$A" "16" "$R"
      run_point "E6_h3" "quiche_userspace_retry" "none" "$A" "16" "$R"
      run_point "E6_h3" "afxdp_quiche_retry" "none" "$A" "16" "$R"
      run_point "E6_h3" "eshield_quiche_always" "none" "$A" "16" "$R"
      run_point "E6_h3" "eshield_quiche_ondemand" "dt" "$A" "16" "$R"
    done
  done
fi

if [ "$STAGE" = "all" ] || [ "$STAGE" = "e7_knot" ]; then
  # E7: Knot DNS 3.3.4 native vs eShield + patched Knot DNS 3.3.4
  for R in $(seq 1 $REPS); do
    for A in none initial bad-token short; do
      setup_knot_doq udp
      run_point "E7_knot" "knot_udp" "none" "$A" "16" "$R"
      setup_knot_doq udp
      run_point "E7_knot" "afxdp_knot_retry" "none" "$A" "16" "$R"
      setup_knot_doq udp
      run_point "E7_knot" "eshield_knot_always" "none" "$A" "16" "$R"
      setup_knot_doq udp
      run_point "E7_knot" "eshield_knot_ondemand" "dt" "$A" "16" "$R"
    done
  done
fi

echo "Campaign complete -> $CSV"
