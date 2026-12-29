#!/usr/bin/env python3
"""Readiness with a registry that comes, goes and does not answer, and IS-04 against IS-05.

  tests/integration/nmos_state.py build/mxl-webrtc-monitor [first port, default 18300]

`mediamtx` must be in PATH or in MEDIAMTX_BIN. The logs stay in a new directory below the temporary one."""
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

BIN = os.path.abspath(sys.argv[1])
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 18300
WEB, NMOS, REG = PORT, PORT + 10, PORT + 20
HERE = os.path.dirname(os.path.abspath(__file__))
DOMAIN, FLOW = "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa", "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb"
SENDER = "30000000-0000-4000-8000-000000000001"
opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
work = tempfile.mkdtemp(prefix="mwm-nmos-")
children = []


def http(path, port=WEB, method="GET", body=None):
    request = urllib.request.Request(f"http://127.0.0.1:{port}{path}", method=method,
                                     data=None if body is None else json.dumps(body).encode(), headers={"Content-Type": "application/json"})
    try:
        with opener.open(request, timeout=5) as answer:
            return answer.status, answer.read().decode()
    except urllib.error.HTTPError as error:
        return error.code, error.read().decode()
    except OSError:
        return 0, ""


def ready():
    code, body = http("/readyz")
    return code, json.loads(body or "{}")


def metric(name):
    return next((float(line.split()[-1]) for line in http("/metrics")[1].splitlines() if line.startswith(name + " ")), None)


def wait_for(check, seconds, what):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if check():
            return
        time.sleep(0.1)
    raise SystemExit(f"FAILED: {what}; /readyz {ready()}, logs in {work}")


def expect(got, want, what):
    if got != want:
        raise SystemExit(f"FAILED: {what}: {got}, expected {want}; logs in {work}")


def start(command, log, **env):
    with open(f"{work}/{log}", "a") as out:
        children.append(subprocess.Popen(command, stdout=out, stderr=out, env=dict(os.environ, **env)))
    return children[-1]


def registry():
    return start([sys.executable, HERE + "/fake_registry.py", str(REG), str(REG + 1)], "registry.log")


def monitor():
    process = launch("monitor.log")
    wait_for(lambda: http("/livez")[0] == 200 and http("/x-nmos/node/v1.3/self", NMOS)[0] == 200, 20, "start")
    return process


def launch(log, web=WEB, state="/state", **env):
    if not os.path.exists(work + state + ".json"):
        with open(work + state + ".json", "w") as file:
            file.write("{}")
    return start([BIN], log, **env, MXL_DOMAIN_SCAN_PATH=work + "/mxl", STATE_DIR=work + state, MONITOR_CHANNELS="1", HOST_ID="nmos-state",
                    NMOS_SEED="nmos-state", ENCODER="x264", MONITOR_CONFIG_FILE=work + state + ".json", NMOS_REGISTRY_ADDRESS="127.0.0.1", NMOS_REGISTRY_PORT=str(REG), NMOS_PORT=str(NMOS),
                    WEB_PORT=str(web), MEDIAMTX_RTSP_PORT=str(PORT + 30), MEDIAMTX_API_URL=f"http://127.0.0.1:{PORT + 31}",
                    MEDIAMTX_WHEP_PORT=str(PORT + 34), MEDIAMTX_HLS_PORT=str(PORT + 35), MEDIAMTX_ICE_UDP_PORT=str(PORT + 36), SHUTDOWN_TIMEOUT_S="8")


def stop(process):
    begin = time.monotonic()
    process.send_signal(signal.SIGTERM)
    code = process.wait(20)
    return code, time.monotonic() - begin


def receivers():
    return sorted(json.loads(http("/x-nmos/node/v1.3/receivers", NMOS)[1]), key=lambda item: item["label"], reverse=True)


def activate(rx, enable, sender, domain, flow):
    code, body = http(f"/x-nmos/connection/v1.2/single/receivers/{rx}/staged", NMOS, "PATCH", {
        "master_enable": enable, "sender_id": sender, "activation": {"mode": "activate_immediate"},
        "transport_params": [{"mxl_domain_id": domain, "mxl_flow_id": flow}]})
    expect(code, 200, "PATCH " + body)


def agree(what, active, sender):
    """IS-04, IS-05 and the monitor's own API show the same connection."""
    video = receivers()[0]
    is05 = json.loads(http(f"/x-nmos/connection/v1.2/single/receivers/{video['id']}/active", NMOS)[1])
    own = json.loads(http("/api/v1/channels")[1])["channels"][0]["video"]
    expect((video["subscription"]["active"], video["subscription"]["sender_id"]), (active, sender if active else None), what + ", IS-04")
    expect((is05["master_enable"], is05["sender_id"]), (active, sender), what + ", IS-05")
    expect((own["master_enable"], own["sender_id"]), (active, sender), what + ", API")
    print("ok:", what)


if "MEDIAMTX_BIN" in os.environ:
    os.environ["PATH"] = os.path.dirname(os.environ["MEDIAMTX_BIN"]) + ":" + os.environ["PATH"]
os.makedirs(work + "/mxl")
try:
    app = monitor()
    time.sleep(3)
    code, body = ready()
    expect((code, body["nmos"], body["nmos_registered"], metric("mxl_webrtc_monitor_nmos_registered")), (503, False, False, 0.0), "no registry yet")
    reg = registry()
    wait_for(lambda: ready()[0] == 200 and ready()[1]["nmos_registered"], 30, "ready after the registration")
    print("ok: 503 before the first registration, then 200")

    expect(launch("second.log", web=PORT + 40, state="/state2").wait(15), 75, "exit code with NMOS_PORT in use")
    print("ok: NMOS_PORT in use, exit 75")

    reg.kill()
    reg.wait()
    wait_for(lambda: not ready()[1]["nmos_registered"], 10, "the lost registry is shown")
    expect((ready()[0], metric("mxl_webrtc_monitor_nmos_registered")), (200, 0.0), "registry lost")
    reg = registry()
    wait_for(lambda: ready()[1]["nmos_registered"], 40, "registered again in an empty registry")
    print("ok: registry lost (still 200) and back empty")

    subprocess.run(["pkill", "-KILL", "-P", str(app.pid), "-x", "mediamtx"], check=True)
    codes = []
    end = time.monotonic() + 3
    while time.monotonic() < end:
        codes.append(ready()[0])
        time.sleep(0.05)
    expect(set(codes), {200}, "/readyz while MediaMTX is away")
    wait_for(lambda: ready()[1]["mediamtx"], 15, "MediaMTX again")
    print("ok: MediaMTX killed (still 200)")

    rx = receivers()[0]["id"]
    ids = [item["id"] for item in receivers()]
    activate(rx, True, SENDER, DOMAIN, FLOW)
    agree("active with a sender", True, SENDER)
    activate(rx, True, None, DOMAIN, FLOW)
    agree("active without a sender", True, None)
    activate(rx, True, SENDER, "auto", FLOW)
    agree("domain auto", True, SENDER)

    # A wrong id is refused and changes nothing, whether it would apply now, later or not yet.
    def sides():
        return [json.loads(http(f"/x-nmos/connection/v1.2/single/receivers/{rx}/{side}", NMOS)[1]) for side in ("staged", "active")]

    def leg(domain, flow):
        return [{"mxl_domain_id": domain, "mxl_flow_id": flow}]

    before = sides()
    for wrong in ({"transport_params": leg("not-a-uuid", FLOW)}, {"transport_params": leg(DOMAIN, "not-a-uuid")}, {"transport_params": leg(DOMAIN, FLOW + "0")},
                  {"transport_params": leg(5, FLOW)}, {"sender_id": "not-a-uuid"}):
        for when in (None, {"mode": "activate_immediate"}, {"mode": "activate_scheduled_relative", "requested_time": "60:0"}):
            patch = dict(wrong, master_enable=False, **({"activation": when} if when else {}))
            code, body = http(f"/x-nmos/connection/v1.2/single/receivers/{rx}/staged", NMOS, "PATCH", patch)
            expect((code, sides() == before), (400, True), f"PATCH {patch}: {body}")
            code, body = http("/x-nmos/connection/v1.2/bulk/receivers", NMOS, "POST", [{"id": rx, "params": patch}])
            expect((code, json.loads(body)[0]["code"], sides() == before), (200, 400, True), f"bulk {patch}: {body}")
    agree("wrong ids refused with 400", True, SENDER)

    activate(rx, False, None, None, None)
    agree("switched off, sender null", False, None)
    stop(app)
    app = monitor()
    agree("switched off, after a restart", False, None)
    expect([item["id"] for item in receivers()], ids, "receiver ids after a restart")
    activate(rx, True, SENDER, DOMAIN, FLOW)
    code, seconds = stop(app)
    expect((code, seconds < 8), (143, True), f"stop after {seconds:.1f} s")
    app = monitor()
    agree("active, after a restart", True, SENDER)

    # The export has the connections; an import sets them through IS-05, and only when asked to.
    def imported(query, document):
        code, body = http("/api/v1/config/import" + query, WEB, "POST", document)
        expect(code, 200, "import " + body)

    def activations():
        with open(work + "/monitor.log") as log:
            return log.read().count('"event":"nmos_activation"')

    export = json.loads(http("/api/v1/config/export")[1])
    count = activations()
    imported("?connections=1", export)
    expect(activations(), count, "activations for the same connections")
    activate(rx, False, None, None, None)
    imported("", export)
    agree("import without the connections", False, None)
    imported("?connections=1", export)
    agree("import with the connections", True, SENDER)
    imported("?connections=1", dict(export, connections={"channels": []}))
    agree("import without this receiver: disconnected", False, SENDER)

    def staged(mode, when=None):
        expect(http(f"/x-nmos/connection/v1.2/single/receivers/{rx}/staged", NMOS, "PATCH", {"activation": {"mode": mode, "requested_time": when}})[0],
               200 if mode is None else 202, f"PATCH activation {mode}")

    staged("activate_scheduled_relative", "60:0")
    code, body = http("/api/v1/config/import?connections=1", WEB, "POST", export)
    expect((code, "channel 1 video" in body), (500, True), "import while a controller holds the receiver: " + body)
    staged(None)
    agree("import refused by the receiver", False, SENDER)
    imported("?connections=1", export)
    stop(app)
    app = monitor()
    agree("imported connection, after a restart", True, SENDER)
    stop(app)

    # Without NMOS receivers the route is set directly, and saved.
    for what in ("import", "restart"):
        app = launch("monitor.log", state="/plain", NMOS_ENABLE="false")
        wait_for(lambda: http("/livez")[0] == 200, 20, "start without NMOS")
        if what == "import":
            imported("?connections=1", export)
        own = json.loads(http("/api/v1/channels")[1])["channels"][0]["video"]
        expect((own["master_enable"], own["mxl_flow_id"], own["sender_id"]), (True, FLOW, SENDER), "NMOS off, " + what)
        stop(app)
    print("ok: import with NMOS off")
    app = monitor()

    # A registry whose host takes connections and never answers.
    reg.kill()
    reg.wait()
    holes = []
    for port in (REG, REG + 1):
        hole = socket.socket()
        hole.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        hole.bind(("127.0.0.1", port))
        hole.listen(64)
        holes.append(hole)
    time.sleep(3)
    slowest = 0.0
    for _ in range(40):
        begin = time.monotonic()
        expect(http("/livez")[0], 200, "/livez with a silent registry")
        ready()
        slowest = max(slowest, time.monotonic() - begin)
        time.sleep(0.05)
    expect(slowest < 1, True, f"/livez and /readyz with a silent registry: {slowest:.2f} s")
    code, seconds = stop(app)
    expect((code, seconds < 9), (143, True), f"stop with a silent registry after {seconds:.1f} s")
    print(f"ok: silent registry, answers within {slowest:.2f} s, exit 143 after {seconds:.1f} s")
finally:
    for child in children:
        if child.poll() is None:
            child.kill()
print("nmos_state: ok")
