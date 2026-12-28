#!/usr/bin/env bash
# A web UI client that stops reading /api/v1/events (a sleeping laptop, a frozen tab) must not
# stop the updates of the other UI clients, must not delay /livez, must be dropped, and SIGTERM
# must still exit 143 in time. Many connections that send nothing must not take /livez away. Before 1.4.3 the main loop waited in send() for that client.
#
#   tests/integration/ui_slow_client.sh build/mxl-webrtc-monitor
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
BIN="${1:-$ROOT/build/mxl-webrtc-monitor}"
MEDIAMTX="${MEDIAMTX_BIN:-/tmp/mediamtx/mediamtx}"
WORK="$(mktemp -d)"
WEB_PORT=18161
GW=""
cleanup() {
  if [[ -n "${GW}" ]]; then kill -KILL "$GW" 2>/dev/null || true; fi
  rm -rf "$WORK"
}
trap cleanup EXIT

export LD_LIBRARY_PATH="${LD_LIBRARY_PATH:-}:/opt/mxl/lib"
export PATH="$(dirname "$MEDIAMTX"):$PATH"
mkdir -p "$WORK/mxl" "$WORK/state"
# 16 channels make each event update a few KB, so a client that does not read fills its socket
# buffers within seconds.
(ulimit -n 1024; MXL_DOMAIN_SCAN_PATH="$WORK/mxl" \
  MONITOR_CHANNELS=16 \
  HOST_ID=ui-slow \
  NMOS_ENABLE=false \
  NMOS_DNS_SD=false \
  NMOS_PORT=13262 \
  WEB_PORT="$WEB_PORT" \
  MEDIAMTX_RTSP_PORT=18574 \
  MEDIAMTX_API_URL="http://127.0.0.1:19977" \
  MEDIAMTX_CONFIG_PATH="$WORK/mediamtx.yml" \
  MEDIAMTX_WHEP_PORT=18879 \
  MEDIAMTX_HLS_PORT=18878 \
  MEDIAMTX_ICE_UDP_PORT=18179 \
  TSL_ENABLE=false \
  STATE_DIR="$WORK/state" \
  SHUTDOWN_TIMEOUT_S=8 \
  LOG_LEVEL=info \
  exec "$BIN" > "$WORK/gw.log" 2>&1) &
GW=$!
for _ in $(seq 1 40); do
  curl --noproxy "*" -fsS "http://127.0.0.1:${WEB_PORT}/livez" >/dev/null 2>&1 && break
  sleep 0.25
done
if ! kill -0 "$GW" 2>/dev/null; then echo "monitor did not start" >&2; cat "$WORK/gw.log" >&2; exit 1; fi

python3 - "$WEB_PORT" "$GW" "$WORK/gw.log" <<'PY'
import base64, os, resource, signal, socket, sys, time, urllib.request

port, gw, log = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))  # no proxy for 127.0.0.1

def ws_connect(rcvbuf=None):
    s = socket.socket()
    if rcvbuf:
        s.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, rcvbuf)
    s.connect(("127.0.0.1", port))
    key = base64.b64encode(os.urandom(16)).decode()
    s.sendall(("GET /api/v1/events HTTP/1.1\r\nHost: x\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
               "Sec-WebSocket-Key: %s\r\nSec-WebSocket-Version: 13\r\n\r\n" % key).encode())
    head = b""
    while b"\r\n\r\n" not in head:
        head += s.recv(1)
    assert b" 101 " in head, head
    return s

stuck = ws_connect(rcvbuf=4096)  # never read from
reader = ws_connect()
reader.settimeout(0.05)
start = time.time()
last_data = start
worst_gap = 0.0
worst_livez = 0.0
while time.time() - start < 40:
    try:
        if reader.recv(65536):
            now = time.time()
            if now - start > 5:  # after the stuck client's buffers are full
                worst_gap = max(worst_gap, now - last_data)
            last_data = now
    except socket.timeout:
        pass
    t0 = time.time()
    try:
        http.open("http://127.0.0.1:%d/livez" % port, timeout=5).read()
        worst_livez = max(worst_livez, time.time() - t0)
    except Exception:
        worst_livez = max(worst_livez, 5.0)
gap = max(worst_gap, time.time() - last_data)
print("normal client: longest gap between updates %.2f s; slowest /livez %.3f s" % (gap, worst_livez))
dropped = '"ui_client_dropped"' in open(log).read()
print("stuck client dropped:", dropped)
# 1100 connections that send nothing, with a limit of 1024 open files (below): the oldest are closed, /livez answers.
_, hard = resource.getrlimit(resource.RLIMIT_NOFILE)
resource.setrlimit(resource.RLIMIT_NOFILE, (min(hard, 4096), hard))
idle = []
for i in range(1100):
    idle.append(socket.create_connection(("127.0.0.1", port), 5))
    if i % 20 == 0:
        time.sleep(0.05)
t0 = time.time()
http.open("http://127.0.0.1:%d/livez" % port, timeout=5).read()
idle_livez = time.time() - t0
print("/livez with %d idle connections: %.3f s" % (len(idle), idle_livez))
# SIGTERM while the stuck client is still open: the monitor must exit within 25 s (before the fix
# it waited for that client for ever)
os.kill(gw, signal.SIGTERM)
t0 = time.time()
while time.time() - t0 < 25:
    try:
        os.kill(gw, 0)
    except ProcessLookupError:
        break
    if open("/proc/%d/stat" % gw).read().split()[2] == "Z":
        break
    time.sleep(0.1)
else:
    print("SIGTERM: still running after 25 s; log tail:")
    print("".join(open(log).readlines()[-8:]))
    sys.exit(1)
print("SIGTERM handled in %.1f s" % (time.time() - t0))
stuck.close()
sys.exit(0 if gap < 2.0 and worst_livez < 0.1 and dropped and idle_livez < 1 else 1)
PY


set +e
wait "$GW"
code=$?
set -e
GW=""
if [[ "$code" != 143 ]]; then
  echo "SIGTERM: expected exit 143, got $code" >&2
  tail -20 "$WORK/gw.log" >&2
  exit 1
fi
echo "slow UI client dropped; others kept their updates; /livez fast; SIGTERM exit 143"
