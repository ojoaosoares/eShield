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
REPS=3
DUR=15

if [ ! -f "$CSV" ]; then
  echo "exp,defense,model,attack,cores,rep,client_qps,atk_pps,cpu_pct,state,ml_evals,ml_avg_ns,retry_tx,token_valid,token_invalid,token_replay,short_dropped" > "$CSV"
fi

deploy_all() {
  echo "=== Deploying eShield + doq_server to $SERVER and flood_quic to $ATTACKER ==="
  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "sudo killall eshield doq_server 2>/dev/null || true; iface=\$(ip -o -4 addr show | awk '/${SRV_IP}/{print \$2; exit}'); [ -n \"\$iface\" ] && sudo ip link set \$iface xdp off 2>/dev/null || true; rm -rf ~/eShield && git clone --depth 1 https://github.com/ojoaosoares/eShield.git ~/eShield && cd ~/eShield && make kmod && make -j\$(nproc) && gcc -O2 -Wall -Wextra -pthread backend/doq_server.c -o bin/doq_server -lngtcp2 -lngtcp2_crypto_gnutls -lgnutls && openssl ecparam -name prime256v1 -genkey -noout -out /tmp/doq_key.pem && openssl req -new -x509 -key /tmp/doq_key.pem -out /tmp/doq_cert.pem -days 365 -subj '/CN=${SRV_IP}' 2>/dev/null && sudo rmmod eshield_crypto 2>/dev/null || true; if [ ! -d /sys/module/eshield_crypto ]; then sudo insmod kmod/eshield_crypto.ko; fi"
  ssh -o ConnectTimeout=20 "jsoares@${ATTACKER}.utah.cloudlab.us" \
    "rm -rf ~/eShield && git clone --depth 1 https://github.com/ojoaosoares/eShield.git ~/eShield && cd ~/eShield && mkdir -p bin && gcc -O2 -pthread tests/flood_quic.c -o bin/flood_quic"
}

setup_knot_doq() {
  local mode="$1" # udp or afxdp
  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" "sudo bash -s" <<EOF
killall doq_server 2>/dev/null || true
cat >/etc/knot/knot.conf <<KCFG
server:
    rundir: "/run/knot"
    user: knot:knot
    listen-quic: ${SRV_IP}@${PORT}
$( [ "$mode" = "afxdp" ] && echo "    xdp:
      listen: ${SRV_IP}@${PORT}
      quic: on" )

zone:
  - domain: example.com
    storage: "/var/lib/knot"
    file: "example.com.zone"
KCFG
printf "example.com. 3600 IN SOA ns1.example.com. admin.example.com. 1 3600 600 86400 300\nexample.com. 3600 IN NS ns1.example.com.\nns1.example.com. 3600 IN A ${SRV_IP}\nwww.example.com. 3600 IN A ${SRV_IP}\n" > /var/lib/knot/example.com.zone
chown knot:knot /var/lib/knot/example.com.zone
systemctl restart knot
EOF
}

run_point() {
  local exp="$1" def="$2" model="$3" atk="$4" cores="$5" rep="$6"
  local iface
  iface=$(ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "ip -o -4 addr show | awk '/${SRV_IP}/{print \$2; exit}'")

  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "sudo ethtool -L $iface combined $cores 2>/dev/null || true; sudo killall eshield 2>/dev/null || true"

  if [[ "$def" == eshield_* ]] || [ "$def" = "doq_native" ]; then
    ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo systemctl stop knot 2>/dev/null || true; sudo killall doq_server 2>/dev/null || true; cd ~/eShield && sudo setsid -f ./bin/doq_server ${SRV_IP} ${PORT} /tmp/doq_cert.pem /tmp/doq_key.pem </dev/null >/tmp/doq.log 2>&1; sleep 0.5"
  fi

  if [[ "$def" == eshield_* ]]; then
    local flags="--port $PORT"
    if [ "$atk" = "short" ]; then
      flags="$flags --enforce-cid"
    fi
    if [ "$def" = "eshield_on_demand" ]; then
      flags="$flags --on-demand --model $model --rate-pps 5000"
    fi
    ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
      "cd ~/eShield && sudo setsid -f ./bin/eshield $iface $flags </dev/null >/tmp/es.log 2>&1; sleep 1"
  fi

  ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "awk '/^cpu /{print \$2+\$3+\$4+\$5+\$6+\$7+\$8, \$5+\$6}' /proc/stat > /tmp/cpu0"

  local atk_tmp
  atk_tmp=$(mktemp)
  if [ "$atk" != "none" ]; then
    ssh -o ConnectTimeout=20 "jsoares@${ATTACKER}.utah.cloudlab.us" \
      "cd ~/eShield && ./bin/flood_quic $SRV_IP $PORT $atk $DUR 8" > "$atk_tmp" &
  fi

  local cli_tmp
  cli_tmp=$(mktemp)
  for h in $CLIENTS; do
    ssh -o ConnectTimeout=20 "jsoares@${h}.utah.cloudlab.us" "bash -s" <<EOF >> "$cli_tmp" &
tmp=\$(mktemp)
END=\$((SECONDS + $DUR))
for w in \$(seq 1 8); do
  (
    c=0
    while [ \$SECONDS -lt \$END ]; do
      if timeout 2 kdig @${SRV_IP} -p ${PORT} +quic +time=1 +retry=0 www.example.com 2>/dev/null | grep -q "status: NOERROR"; then
        c=\$((c+1))
      fi
    done
    echo \$c >> "\$tmp"
  ) &
done
wait
awk -v d="$DUR" '{s+=\$1} END{printf "%.1f\n", s/d}' "\$tmp"
rm -f "\$tmp"
EOF
  done
  wait

  local qps atk_pps cpu_pct es_stats
  qps=$(awk '{s+=$1} END{printf "%.1f", s+0}' "$cli_tmp")
  atk_pps=$(awk -F'pps=' 'NF>1{print $2+0}' "$atk_tmp" 2>/dev/null || echo 0)
  [ -z "$atk_pps" ] && atk_pps=0
  rm -f "$cli_tmp" "$atk_tmp"

  cpu_pct=$(ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
    "read t0 i0 < /tmp/cpu0; read _ u n s i io irq sirq _ < /proc/stat; t1=\$((u+n+s+i+io+irq+sirq)); i1=\$((i+io)); dt=\$((t1-t0)); di=\$((i1-i0)); if [ \$dt -gt 0 ]; then awk \"BEGIN{printf \\\"%.2f\\\", 100.0*(\$dt-\$di)/\$dt}\"; else echo 0; fi")

  if [[ "$def" == eshield_* ]]; then
    es_stats=$(ssh -o ConnectTimeout=20 "jsoares@${SERVER}.utah.cloudlab.us" \
      "sudo killall -INT eshield 2>/dev/null || true; sleep 0.5; grep '\[eShield stats\]' /tmp/es.log | tail -n 1 | awk '{for(i=1;i<=NF;i++){split(\$i,a,\"=\"); m[a[1]]=a[2]}} END{printf \"%s,%s,%s,%s,%s,%s,%s,%s\", m[\"state\"],m[\"ml_evals\"],m[\"ml_avg_ns\"],m[\"retry_tx\"],m[\"token_valid\"],m[\"token_invalid\"],m[\"token_replay\"],m[\"short_dropped\"]}'")
  else
    es_stats="N/A,0,0,0,0,0,0,0"
  fi

  echo "$exp,$def,$model,$atk,$cores,$rep,$qps,$atk_pps,$cpu_pct,$es_stats" >> "$CSV"
}

deploy_all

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

setup_knot_doq afxdp
for R in $(seq 1 $REPS); do
  for A in none initial bad-token short; do
    run_point "E1_E2_afxdp" "knot_afxdp" "none" "$A" "16" "$R"
  done
done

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

echo "Campaign complete -> $CSV"
