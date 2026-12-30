#!/bin/bash
# Loopback only; exit both instances even if a test fails.
set -eu
cd "$(dirname "$0")/.."
mkdir -p Saved/Network
logs="$PWD/Saved/Network"
flags=(-unattended -nosplash -nosound -nullrhi -NoSteam -NoEOS -multihome=127.0.0.1 -stdout -FullStdOutLogOutput -ExecCmds='t.MaxFPS 30' -milepair)
Tools/ue.sh /Engine/Maps/Entry -server -port=17935 "${flags[@]}" >"$logs/host.log" 2>&1 &
host=$!
trap 'kill "$host" ${client:-} 2>/dev/null || true' EXIT
for i in {1..90}; do grep -q 'MILE loaded' "$logs/host.log" && break; sleep 1; done
grep -q 'MILE loaded' "$logs/host.log"
Tools/ue.sh 127.0.0.1:17935 -game "${flags[@]}" >"$logs/join.log" 2>&1 &
client=$!
for i in {1..75}; do grep -q 'MILE joined' "$logs/join.log" && grep -q 'MILE received torch rpc' "$logs/host.log" && break; sleep 1; done
grep 'MILE send torch' "$logs/join.log" && grep 'MILE received torch rpc' "$logs/host.log" && grep 'MILE joined' "$logs/join.log"
