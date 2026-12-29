#!/usr/bin/env python3
"""A source that pauses, stops, disappears or is made again must come back by itself.

usage: reopen.py <mxl-webrtc-monitor> <mxl-flow-writer> [case ...]    (mediamtx in PATH or MEDIAMTX_BIN)

One channel (video and audio of the same writer, routed by IS-05). The proof is what a viewer gets:
the channel's RTSP stream is decoded all the time, and every case waits for the luma of the new
source in the picture and for its level in the audio meters. Limit: 3 s after the source is back.
The flows and monitor.log stay in /dev/shm/mwm-reopen-* (a few MB).
"""

import json
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
import urllib.request

BIN, WRITER = sys.argv[1:3]
ONLY = sys.argv[3:]
LIMIT_S = 3.0
# Another raster or rate is a new RTSP stream. MediaMTX takes 1 s per track for its SETUP, once for the
# monitor (that is inside the 3 s) and once for the reader of this test.
READER_S = 2.5
WEB = int(os.environ.get("REOPEN_WEB_PORT", "18140"))
NMOS, RTSP, API, HLS, WHEP, ICE = (WEB + n for n in (1, 3, 4, 6, 7, 8))
DOMAIN_ID = "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa"
OTHER_ID = "cccccccc-cccc-4ccc-8ccc-cccccccccccc"
VIDEO = "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb"
AUDIO = "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbb2"
OLD, NEW, BLACK = 300, 800, 64  # 10-bit luma; the audio level is luma / 1000

work = tempfile.mkdtemp(prefix="mwm-reopen-", dir="/dev/shm")
root = work + "/mxl"
# The directory name of the other domain is the beginning of this one's.
source, other, trash = root + "/cam10", root + "/cam1", work + "/trash"
twin = root + "/cam10-twin"  # a second directory with the domain id of `source`
writers = []


class Viewer:
    """Decodes the channel's stream like a viewer; a stream that ended is opened again."""

    def __init__(self):
        self.luma = -1
        self.at = 0.0
        self.seen = []
        self.running = True
        self.process = None
        threading.Thread(target=self.run, daemon=True).start()

    def run(self):
        while self.running:
            self.process = subprocess.Popen(
                ["gst-launch-1.0", "-q", "rtspsrc", f"location=rtsp://127.0.0.1:{RTSP}/mxl-webrtc-monitor/ch1", "protocols=tcp",
                 "latency=0", "!", "rtph264depay", "!", "h264parse", "!", "avdec_h264", "max-threads=1", "!", "videoscale", "!",
                 "video/x-raw,width=16,height=16", "!", "videoconvert", "!", "video/x-raw,format=GRAY8", "!", "fdsink", "sync=false"],
                stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
            while True:
                frame = self.process.stdout.read(256)
                if len(frame) < 256:
                    break
                # GRAY8 is full range or video range, by the caps: only differences count, see match().
                self.luma, self.at = frame[56], time.monotonic()
                self.seen.append((self.at, self.luma))
            self.process.wait()
            time.sleep(0.1)

    def stop(self):
        self.running = False
        self.process.kill()


def shows(luma):
    """The newest decoded picture is less than 0.5 s old and has this luma."""
    return time.monotonic() - viewer.at < 0.5 and match(viewer.luma, luma)


def match(value, luma):
    return min(abs(value - luma / 4), abs(value - (luma / 4 - 16) * 255 / 219)) < 6


def http(path, body=None, method="GET", port=WEB):
    request = urllib.request.Request(f"http://127.0.0.1:{port}{path}", method=method, data=body,
                                     headers={"Content-Type": "application/json"})
    with urllib.request.build_opener(urllib.request.ProxyHandler({})).open(request, timeout=5) as reply:
        return reply.read().decode()


def channel():
    return json.loads(http("/api/v1/channels"))["channels"][0]


def heard(luma):
    """The left meter is at this source's level (a square wave, so peak = level)."""
    peaks = channel()["meters"]["peak_dbfs"]
    return bool(peaks) and abs(10 ** (peaks[0] / 20) - luma / 1000) < 0.02


def metric(name, *labels):
    total = 0.0
    for line in http("/metrics").splitlines():
        if line.startswith("mxl_webrtc_monitor_" + name + "{") and all(label in line for label in labels):
            total += float(line.rsplit(" ", 1)[1])
    return total


def wait_for(check, seconds):
    start = time.monotonic()
    while time.monotonic() - start < seconds:
        if check():
            return time.monotonic() - start
        time.sleep(0.02)
    return None


def write(luma, domain=None, rate=50, size=(192, 108), scan="p", invalid=0, video=VIDEO):
    path = domain or source
    ids = {source: DOMAIN_ID, twin: DOMAIN_ID, other: OTHER_ID}.get(path, OTHER_ID)
    writers.append(subprocess.Popen([WRITER, path, ids, video, AUDIO, "600", *map(str, size), str(rate), scan, str(luma), str(invalid)],
                                    stdout=subprocess.DEVNULL))
    return writers[-1]


def log_count(event):
    with open(work + "/monitor.log") as text:
        return text.read().count(f'"event":"{event}"')


def end(writer):
    writer.kill()
    writer.wait()


def away(path):
    """Moves a directory out of the MXL root at once (open files stay readable, as after a delete)."""
    os.makedirs(trash, exist_ok=True)
    if os.path.exists(path):
        os.rename(path, f"{trash}/{time.time_ns()}")


def flows_away():
    for flow in (VIDEO, AUDIO):
        away(f"{source}/{flow}.mxl-flow")


def patch(enable, domain_id=DOMAIN_ID, flow=VIDEO, kind="Video"):
    receivers = json.loads(http("/x-nmos/node/v1.3/receivers", port=NMOS))
    receiver = next(r["id"] for r in receivers if r["label"].endswith(kind))
    http(f"/x-nmos/connection/v1.2/single/receivers/{receiver}/staged", json.dumps({
        "sender_id": None, "master_enable": enable, "activation": {"mode": "activate_immediate"},
        "transport_params": [{"mxl_domain_id": domain_id, "mxl_flow_id": flow}]}).encode(), "PATCH", NMOS)


def gone(seconds):
    """The source is away: after 2 s neither the old picture nor the old audio level is shown."""
    time.sleep(2)
    now = channel()
    for kind in ("video", "audio"):
        if now[kind]["state"] not in ("no_signal", "waiting"):
            raise AssertionError(f"source away for 2 s, but {kind} is {now[kind]['state']}")
    if match(viewer.luma, OLD) or not shows(BLACK):
        raise AssertionError(f"source away for 2 s, but the stream shows {viewer.luma}, {time.monotonic() - viewer.at:.1f} s old")
    if heard(OLD):
        raise AssertionError("source away for 2 s, but the meters show its last level")
    time.sleep(seconds - 2)


# Each case gets the running writer (luma OLD) and returns the luma to wait for once the source is back.
def pause(writer):
    writer.send_signal(signal.SIGSTOP)
    try:
        gone(5)
    finally:
        writer.send_signal(signal.SIGCONT)
    return OLD


def paused_shortly(writer):
    """A writer that skips 0.3 s of the same flow: these samples are counted as missing."""
    before = metric("input_missing_samples_total")
    writer.send_signal(signal.SIGSTOP)
    time.sleep(0.3)
    writer.send_signal(signal.SIGCONT)
    if wait_for(lambda: metric("input_missing_samples_total") - before >= 0.2 * 48000, 3) is None:
        raise AssertionError(f"{metric('input_missing_samples_total') - before:.0f} missing audio samples counted for 0.3 s")
    time.sleep(1)
    counted = metric("input_missing_samples_total") - before
    if counted > 0.6 * 48000:
        raise AssertionError(f"{counted:.0f} missing audio samples counted for 0.3 s")
    print(f"missing audio samples for a gap of 0.3 s: {counted:.0f}")
    return OLD


def deleted(writer, seconds=5):
    end(writer)
    flows_away()
    gone(seconds)
    write(NEW)
    return NEW


def deleted_long(writer):
    return deleted(writer, 10)


def replaced(writer, **options):
    """A new flow at once: the head of the old one stands still."""
    end(writer)
    flows_away()
    write(NEW, **options)
    return NEW


def replaced_slower(writer):
    return replaced(writer, rate=25)


def replaced_raster(writer):
    return replaced(writer, size=(384, 216))


def replaced_interlaced(writer):
    """The first field, which the preview shows, is 800 in its upper half, where the test looks."""
    end(writer)
    flows_away()
    write(NEW, rate=25, scan="tff", size=(192, 216))
    return NEW


def replaced_after_invalid(writer):
    """The last grain of the old flow is invalid (flag set, no slices)."""
    end(writer)
    flows_away()
    last = write(OLD, invalid=-50)
    time.sleep(2)
    return replaced(last)


def killed(writer):
    end(writer)
    gone(5)
    write(NEW)
    return NEW


def domain_gone(writer, seconds=5):
    end(writer)
    away(source)
    gone(seconds)
    write(NEW)
    return NEW


def domain_gone_long(writer):
    return domain_gone(writer, 10)


def renamed(writer):
    """As a mirror is rebuilt: the new flow is complete and running before it is moved into place."""
    write(NEW, domain=work + "/next")
    time.sleep(0.5)
    end(writer)
    flows_away()
    for flow in (VIDEO, AUDIO):
        os.rename(f"{work}/next/{flow}.mxl-flow", f"{source}/{flow}.mxl-flow")
    return NEW


def same_activation(writer):
    """An unchanged IS-05 activation right after the flow was replaced."""
    luma = replaced(writer)
    patch(True)
    return luma


def off_on(writer):
    for kind, flow in (("Video", VIDEO), ("Audio", AUDIO)):
        patch(False, flow=flow, kind=kind)
    if wait_for(lambda: shows(BLACK), 2) is None:
        raise AssertionError("the picture stays after master_enable false")
    if wait_for(lambda: not heard(OLD), 2) is None:
        raise AssertionError("the level stays after master_enable false")
    for kind, flow in (("Video", VIDEO), ("Audio", AUDIO)):
        patch(True, flow=flow, kind=kind)
    return OLD


def other_domain(writer):
    """A re-route to a domain whose directory name is the beginning of the current one's."""
    write(NEW, domain=other)
    time.sleep(0.5)
    patch(True, OTHER_ID, VIDEO)
    patch(True, OTHER_ID, AUDIO, "Audio")
    return NEW


def mark_mirror(path):
    with open(path + "/domain_def.json", "w") as out:
        json.dump({"id": DOMAIN_ID, "x-mxl-fabrics-agent": {"mirror": True}}, out)


def origin_dead(writer):
    """The source moved to another host: its killed writer left the flows here, the mirror has the live ones."""
    end(writer)
    write(NEW, domain=twin)
    time.sleep(0.2)
    mark_mirror(twin)
    return NEW


def mirror_dead(writer):
    """The source moved to this host: the mirror's flows stay without a writer, the origin has the live ones."""
    mark_mirror(source)
    end(writer)
    write(NEW, domain=twin)
    return NEW


def back_home(writer):
    """The source moved away (live in the mirror) and back: now the older directory has the live flows."""
    end(writer)
    mirrored = write(NEW, domain=twin)
    if wait_for(lambda: shows(NEW) and heard(NEW), 10) is None:
        raise AssertionError("the live flows of the mirror are not used")
    end(mirrored)
    write(OLD)
    return OLD


def both_dead(writer):
    """Dead flows in both directories, then the older one lives again."""
    end(writer)
    mirrored = write(NEW, domain=twin)
    if wait_for(lambda: shows(NEW) and heard(NEW), 10) is None:
        raise AssertionError("the live flows of the mirror are not used")
    end(mirrored)
    if wait_for(lambda: shows(BLACK), 4) is None:
        raise AssertionError("a dead flow is shown")
    before = log_count("flow_moved")
    time.sleep(4)
    if log_count("flow_moved") != before:
        raise AssertionError("the reader goes back and forth between two dead flows")
    write(OLD)
    return OLD


def copied(writer):
    """Files copied by another tool are invalid for MXL at every read: no fast loop, then a real writer."""
    end(writer)
    for flow in (VIDEO, AUDIO):
        path = f"{source}/{flow}.mxl-flow"
        shutil.copytree(path, path + ".copy")
        away(path)
        os.rename(path + ".copy", path)
    time.sleep(1)
    before = metric("flow_reopens_total")
    time.sleep(4)
    if metric("flow_reopens_total") - before > 6:
        raise AssertionError(f"opened {metric('flow_reopens_total') - before:.0f} times in 4 s")
    flows_away()
    write(NEW)
    return NEW


CASES = [pause, paused_shortly, deleted, deleted_long, replaced, replaced_slower, replaced_raster, replaced_interlaced, replaced_after_invalid, killed,
         domain_gone, domain_gone_long, renamed, same_activation, off_on, other_domain, origin_dead, mirror_dead, back_home, both_dead, copied]


# The channel's format after a case that changes it.
FORMATS = {replaced_slower: "108p25", replaced_raster: "216p50", replaced_interlaced: "216i50"}


def invalid_grains():
    """Every second grain is invalid: the last valid picture holds, no black in between."""
    write(OLD, invalid=2)
    if wait_for(lambda: shows(OLD), 10) is None:
        raise AssertionError("no picture")
    time.sleep(1)
    start, missing = len(viewer.seen), metric("missing_grains_total")
    states = set()
    until = time.monotonic() + 5
    while time.monotonic() < until:
        states.add(channel()["video"]["state"])
        time.sleep(0.01)
    pictures = [luma for _, luma in viewer.seen[start:]]
    wrong = sum(not match(luma, OLD) for luma in pictures)
    print(f"every 2nd grain invalid, 5 s: {len(pictures)} pictures, {wrong} of them not the source, states {sorted(states)}, "
          f"missing {metric('missing_grains_total') - missing:.0f}")
    if wrong or states != {"running"} or len(pictures) < 200:
        raise AssertionError("the picture is not stable")


def stop_writers():
    for writer in writers:
        if writer.poll() is None:
            writer.send_signal(signal.SIGCONT)
            end(writer)
    writers.clear()


def reset():
    """The routes and directories every case expects."""
    stop_writers()
    for path in (source, twin, other, work + "/next"):
        away(path)
    for kind, flow in (("Video", VIDEO), ("Audio", AUDIO)):
        patch(False, flow=flow, kind=kind)
        patch(True, flow=flow, kind=kind)


def run(case):
    reset()
    if case is invalid_grains:
        return invalid_grains()
    writer = write(OLD)
    if wait_for(lambda: shows(OLD) and heard(OLD), 15) is None:
        raise AssertionError(f"the source is not shown before the case: luma {viewer.luma}, {channel()['video']}, {channel()['meters']}")
    before = metric("flow_reopens_total")
    want = case(writer)
    start = time.monotonic()
    checks = {"picture": lambda: shows(want), "audio": lambda: heard(want)}
    limits = {"picture": LIMIT_S, "audio": LIMIT_S}
    if case in FORMATS:
        checks["published"] = lambda: (channel()["format"], channel()["preview"]["state"]) == (FORMATS[case], "publishing")
        limits.update(published=LIMIT_S, picture=LIMIT_S + READER_S)
    times = {}
    while time.monotonic() - start < 12 and len(times) < len(checks):
        for what, check in checks.items():
            if what not in times and check():
                times[what] = time.monotonic() - start
        time.sleep(0.02)
    text = ", ".join(f"{what} {times[what]:.1f} s" if what in times else f"{what} never" for what in checks)
    if any(times.get(what, 99) > limit for what, limit in limits.items()):
        raise AssertionError(text)
    time.sleep(0.5)
    if not shows(want) or not heard(want):
        raise AssertionError(f"{text}, but it did not stay: luma {viewer.luma}, {channel()['meters']['peak_dbfs']}")
    print(f"{case.__name__}: ok, {text}, flows opened again +{metric('flow_reopens_total') - before:.0f}")
    return None


os.makedirs(root)
if "MEDIAMTX_BIN" in os.environ:
    os.environ["PATH"] = os.path.dirname(os.environ["MEDIAMTX_BIN"]) + ":" + os.environ["PATH"]
env = dict(os.environ, MXL_DOMAIN_SCAN_PATH=root, MONITOR_CHANNELS="1", STATE_DIR=work + "/config", ENCODER="x264", HOST_ID="reopen",
           NMOS_REGISTRY_ADDRESS="", NMOS_PORT=str(NMOS), NMOS_SEED="reopen", WEB_PORT=str(WEB), MONITOR_PREVIEW_HEIGHT="108",
           MEDIAMTX_RTSP_PORT=str(RTSP), MEDIAMTX_API_URL=f"http://127.0.0.1:{API}", MEDIAMTX_HLS_PORT=str(HLS),
           MEDIAMTX_WHEP_PORT=str(WHEP), MEDIAMTX_ICE_UDP_PORT=str(ICE), CH1_OVERLAY="false")
log = open(work + "/monitor.log", "w")
monitor = subprocess.Popen([BIN], env=env, stdout=log, stderr=log)
viewer = Viewer()
failed = []


def alive():
    try:
        return http("/livez") and http("/x-nmos/node/v1.3/self", port=NMOS)
    except OSError:
        return False


try:
    if wait_for(alive, 15) is None:
        raise SystemExit("the monitor did not start")
    for test in [*CASES, invalid_grains]:
        if ONLY and test.__name__ not in ONLY:
            continue
        try:
            run(test)
        except AssertionError as problem:
            failed.append(test.__name__)
            print(f"{test.__name__}: FAILED, {problem}")
        sys.stdout.flush()
    if monitor.poll() is not None:
        failed.append(f"the monitor ended with {monitor.returncode}")
    else:
        monitor.send_signal(signal.SIGTERM)
        if monitor.wait(15) != 143:
            failed.append(f"exit code {monitor.returncode} after SIGTERM")
finally:
    viewer.stop()
    if monitor.poll() is None:
        monitor.kill()
    stop_writers()
    log.close()
    if failed:
        with open(work + "/monitor.log") as text:
            print("".join(text.readlines()[-30:]), file=sys.stderr)
        print("failed: " + ", ".join(failed))
    else:
        print("reopen: ok")
sys.exit(1 if failed else 0)
