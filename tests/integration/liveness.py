#!/usr/bin/env python3
"""/livez with a media thread that hangs, and without inputs, registry and preview server; wrong settings end the start.

  tests/integration/liveness.py build/mxl-webrtc-monitor build/mxl-flow-writer [first port, default 18400]

The video thread is held for real: the flow definition it reads is a FIFO that nobody writes. The logs stay
in a new directory below the temporary one."""
import json
import os
import signal
import socket
import subprocess
import sys
import tempfile
import time
import urllib.error
import urllib.request

BIN, WRITER = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
PORT = int(sys.argv[3]) if len(sys.argv) > 3 else 18400
WEB, NMOS = PORT, PORT + 10
DOMAIN, VIDEO, AUDIO = "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa", "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb", "cccccccc-cccc-4ccc-8ccc-cccccccccccc"
opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
work = tempfile.mkdtemp(prefix="mwm-live-", dir="/dev/shm" if os.path.isdir("/dev/shm") else None)
children = []


def http(path, port=WEB, method="GET", body=None):
    request = urllib.request.Request(f"http://127.0.0.1:{port}{path}", method=method,
                                     data=None if body is None else json.dumps(body).encode(), headers={"Content-Type": "application/json"})
    try:
        with opener.open(request, timeout=3) as answer:
            return answer.status, answer.read().decode()
    except urllib.error.HTTPError as error:
        return error.code, error.read().decode()
    except OSError:
        return 0, ""


def fail(what):
    raise SystemExit(f"FAILED: {what}; logs in {work}")


def wait_for(check, seconds, what):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if check():
            return time.monotonic() - end + seconds
        time.sleep(0.1)
    fail(f"{what}; /livez {http('/livez')}")


def start(command, log, **env):
    with open(f"{work}/{log}", "a") as out:
        children.append(subprocess.Popen(command, stdout=out, stderr=out, env=dict(os.environ, **env)))
    return children[-1]


def monitor(log, **env):
    settings = dict(MXL_DOMAIN_SCAN_PATH=work + "/mxl", STATE_DIR=work + "/state", MONITOR_CHANNELS="2", HOST_ID="live", ENCODER="x264",
                    MONITOR_PUBLIC_IP="192.0.2.1", NMOS_PORT=str(NMOS), WEB_PORT=str(WEB), MEDIAMTX_RTSP_PORT=str(PORT + 30),
                    MEDIAMTX_API_URL=f"http://127.0.0.1:{PORT + 31}", MEDIAMTX_WHEP_PORT=str(PORT + 34), MEDIAMTX_HLS_PORT=str(PORT + 35),
                    MEDIAMTX_ICE_UDP_PORT=str(PORT + 36))
    return start([BIN], log, **dict(settings, **env))


def route(channel, kind, flow):
    listed = json.loads(http("/x-nmos/node/v1.3/receivers", NMOS)[1])
    rx = next(item["id"] for item in listed if item["label"] == f"Monitor {channel} {kind}")
    code, body = http(f"/x-nmos/connection/v1.2/single/receivers/{rx}/staged", NMOS, "PATCH", {
        "master_enable": True, "activation": {"mode": "activate_immediate"}, "transport_params": [{"mxl_domain_id": DOMAIN, "mxl_flow_id": flow}]})
    if code != 200:
        fail(f"PATCH {code} {body}")


def stays_live(seconds, what):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        code, body = http("/livez")
        if code != 200:
            fail(f"/livez {code} {body} {what}")
        time.sleep(0.2)
    print("ok: 200", what)


def stop(process):
    process.send_signal(signal.SIGTERM)
    code = process.wait(15)
    if code != 143:
        fail(f"exit code {code}, expected 143")


def log_has(log, text):
    with open(f"{work}/{log}") as lines:
        return text in lines.read()


if "MEDIAMTX_BIN" in os.environ:
    os.environ["PATH"] = os.path.dirname(os.environ["MEDIAMTX_BIN"]) + ":" + os.environ["PATH"]
os.makedirs(work + "/mxl/src")
try:
    for setting, value in {"NMOS_DNS_SD": "ture", "TSL_ENABLE": "2", "MXL_CLEANUP_ON_EXIT": "enabled", "CH1_OVERLAY": "x", "LOG_LEVEL": "verbose"}.items():
        code = monitor(setting + ".log", **{setting: value}).wait(10)
        if code != 78 or not log_has(setting + ".log", setting):
            fail(f"{setting}={value}: exit {code}, expected 78 with the name of the setting")
    print("ok: wrong settings, exit 78 with the name")

    # A preview server whose host takes no connection: nothing answers, not even a refusal (its queue is full).
    hole = socket.socket()
    hole.bind(("127.0.0.1", 0))
    hole.listen(0)
    fillers = []
    for _ in range(4):
        filler = socket.socket()
        filler.setblocking(False)
        filler.connect_ex(hole.getsockname())
        fillers.append(filler)
    # Two channels with one label; an empty value is not set.
    app = monitor("silent.log", PREVIEW_PUBLISH_URL=f"rtsp://127.0.0.1:{hole.getsockname()[1]}", CH1_VIDEO_LABEL="PGM", CH2_VIDEO_LABEL="PGM", LOG_LEVEL="", TSL_ENABLE="",
                  NMOS_REGISTRY_ADDRESS="127.0.0.1", NMOS_REGISTRY_PORT=str(PORT + 20))
    wait_for(lambda: http("/livez")[0] == 200, 20, "start")
    stays_live(25, "without inputs and registry, and with a preview server that does not answer")
    wait_for(lambda: log_has("silent.log", '"channel_label_duplicate","label":"PGM","channels":"1,2"'), 5, "the warning for the label")
    stop(app)

    start([WRITER, work + "/mxl/src", DOMAIN, VIDEO, AUDIO, "120", "640", "360", "25"], "writer.log")
    app = monitor("app.log")
    wait_for(lambda: http("/x-nmos/node/v1.3/receivers", NMOS)[1].count("Monitor 2 Audio") > 0, 20, "start")
    definition = f"{work}/mxl/src/{VIDEO}.mxl-flow/flow_def.json"
    wait_for(lambda: os.path.exists(definition), 10, "the flow")
    os.rename(definition, work + "/flow_def.json")
    os.mkfifo(definition)
    route(2, "Video", VIDEO)
    stays_live(8, "while a thread hangs for less than 10 s")
    wait_for(lambda: http("/livez")[0] == 503, 6, "503 with a thread that hangs")
    if http("/livez")[1] != '{"status":"stalled","thread":"channel 2 video"}':
        fail(f"body {http('/livez')}")
    wait_for(lambda: log_has("app.log", '"media_thread_stalled","thread":"channel 2 video"'), 2, "the log line")
    print("ok: 503 with the thread's name")
    # A writer that opens and closes: the thread reads the end of the file. Then the real definition is back.
    fifo = os.open(definition, os.O_RDWR)
    os.rename(work + "/flow_def.json", definition)
    os.close(fifo)
    wait_for(lambda: http("/livez")[0] == 200, 5, "200 when the thread moves again")
    print("ok: 200 again")
    stop(app)

    # The built-in MediaMTX: slow at the start, then frozen (SIGSTOP) while a preview is built anew and at the stop.
    registry = str(PORT + 20), str(PORT + 21)
    start([sys.executable, os.path.dirname(os.path.abspath(__file__)) + "/fake_registry.py", *registry], "registry.log")
    app = monitor("frozen.log", STATE_DIR=work + "/state2", NMOS_REGISTRY_ADDRESS="127.0.0.1", NMOS_REGISTRY_PORT=registry[0], SHUTDOWN_TIMEOUT_S="8")

    def server():
        return subprocess.run(["pgrep", "-P", str(app.pid), "-x", "mediamtx"], capture_output=True, text=True).stdout.split()

    def publishing():
        return [c["preview"]["state"] for c in json.loads(http("/api/v1/channels")[1] or '{"channels":[]}')["channels"]] == ["publishing"] * 2

    wait_for(server, 10, "MediaMTX")
    frozen = int(server()[0])
    os.kill(frozen, signal.SIGSTOP)
    time.sleep(4)
    os.kill(frozen, signal.SIGCONT)
    print(f"ok: publishing {wait_for(publishing, 20, 'publishing with a MediaMTX that starts slowly'):.1f} s after a slow start")
    node = json.loads(http("/api/v1/nmos")[1])["node_id"]
    query = f"/x-nmos/query/v1.3/nodes/{node}"
    wait_for(lambda: http(query, int(registry[1]))[0] == 200, 20, "registered")

    os.kill(frozen, signal.SIGSTOP)
    for channel in (1, 2):
        http(f"/api/v1/channels/{channel}", WEB, "PATCH", {"video_bitrate_kbps": 1500})
    stays_live(25, "while previews are built anew with a frozen MediaMTX")
    os.kill(frozen, signal.SIGCONT)
    wait_for(publishing, 30, "publishing again")
    os.kill(frozen, signal.SIGSTOP)
    stop(app)
    code = http(query, int(registry[1]))[0]
    try:
        os.kill(frozen, signal.SIGKILL)
    except ProcessLookupError:
        pass  # the monitor has already killed it
    if code != 404:
        fail(f"the node is still in the registry after the stop: {code}")
    print("ok: the node leaves the registry although MediaMTX is frozen")
finally:
    for child in children:
        if child.poll() is None:
            child.kill()
print("liveness: ok")
