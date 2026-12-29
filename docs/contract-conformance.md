# Conformance

How mxl-webrtc-monitor meets the contract for MXL media functions. Status: met, gap, or not applicable. § means `SPECIFICATION.md`. "Tested with the image" means by hand with the container image, not in CI.

127 met, 11 gaps, 51 not applicable.

| Id | Status | Evidence |
| --- | --- | --- |
| CON-1 | met | This table. The gaps below are open. |
| CON-2 | met | This table. |
| CON-3 | met | This table: a deviation from a SHOULD is a gap with "SHOULD" in the text, or is named with "SHOULD". |
| CON-4 | met | This file. |
| CFG-1 | met | `src/config/config.cpp`; one optional JSON file (`MONITOR_CONFIG_FILE`). |
| CFG-2 | met | `tests/unit/test_config.cpp` "config defaults and precedence". |
| CFG-3 | met | `tests/unit/test_platform.cpp` "unknown environment variables are ignored". |
| CFG-4 | met | Exit 78 with the name of the setting: `tests/integration/liveness.py`, `tests/unit/test_config.cpp` "yes/no settings and the log level take their words only, and say which setting is wrong". |
| CFG-5 | met | README "Settings". |
| CFG-6 | met | README "Settings"; the names of 1.2.0 stay as aliases. |
| CFG-7 | met | There are no secrets. |
| CFG-8 | met | Nothing is fetched at start. No proxy settings are used. |
| CFG-9 | met | `is05.json` holds only the connections; the environment wins over `MONITOR_CONFIG_FILE`. |
| MXL-1 | met | `src/domain/scan.cpp`; `tests/unit/test_domain.cpp`. Two directories with one domain id: `tests/integration/reopen.py` "origin_dead", "mirror_dead", "back_home", "both_dead". |
| MXL-2 | not applicable | It writes no flows and has no output domain, so there is no foreign domain to refuse. |
| MXL-3 | not applicable | No output domain. |
| MXL-4 | met | It only reads; tested with a read-only MXL root. |
| MXL-5 | not applicable | No output domain. |
| MXL-6 | met | No `hostIPC` in `deploy/`; tested in a container with its own IPC namespace. |
| MXL-7 | met | Reads `video/v210`, `video/v210a` and `audio/float32`. |
| MXL-8 | not applicable | It writes no flows. |
| MXL-9 | not applicable | It writes no flows. |
| MXL-10 | not applicable | It writes no flows. |
| MXL-11 | not applicable | It writes no flows. |
| MXL-12 | met | `tests/integration/reopen.py`: the new picture and sound within 3 s. A flow that comes back in another format is a new stream: published after 2.2 s, in an RTSP player after about 5 s (a browser was not measured). |
| MXL-13 | met | Video: missing, late and dropped grains. Audio: `input_missing_samples_total`; `tests/unit/test_audio.cpp` "missing audio samples", `tests/integration/reopen.py` (`paused_shortly`). |
| MXL-14 | met | `READ_OFFSET_GRAINS`. |
| MXL-15 | met | Commit in `docker/Dockerfile` and `.github/workflows/ci.yaml`. |
| MXL-16 | not applicable | A rule for the whole installation; the commit is in the label `io.dmf.mxl.revision`. |
| MXL-17 | met | No change of the commit is pending; it would be an entry of its own in `CHANGELOG.md`. |
| MXL-18 | met | It runs no clean-up of domains. |
| TIM-1 | met | MXL time functions in `src/media/engine.cpp`. |
| TIM-2 | met | Reads follow the head of the flow and the MXL time; no clock of its own. |
| TIM-3 | met | Log `timing_untrusted`, `timing_trusted` in `/readyz` and as metric; the start goes on. |
| TIM-4 | met | `tests/unit/test_audio.cpp` "audio follows the pushed video timeline". |
| TIM-5 | gap | The read offset and the encoder latency are documented, the latter also as metric. The whole delay to the browser is not measured. |
| NMOS-1 | met | nmos-cpp. The AMWA test suites were not run. |
| NMOS-2 | met | `src/nmos/node.cpp`. |
| NMOS-3 | met | UUIDv5 (§4.1); the same receiver ids after a restart in `tests/integration/nmos_state.py`. |
| NMOS-4 | met | The id depends on the fixed channel number. |
| NMOS-5 | met | `tests/unit/test_ids.cpp`. |
| NMOS-6 | met | `NMOS_LABEL`. |
| NMOS-7 | met | On node and device (`src/nmos/node.cpp`). |
| NMOS-8 | met | `Monitor <n>:Video`, `Monitor <n>:Audio`. |
| NMOS-9 | met | §4.1: `Monitor <n> Video`, `Monitor <n> Audio`. |
| NMOS-10 | met | Labels are unique within the node. |
| NMOS-11 | not applicable | The labels of the receivers cannot be changed. The labels of the channels are only for the picture and the UI. |
| NMOS-12 | met | `MONITOR_CHANNELS`. |
| NMOS-13 | met | `tests/unit/test_platform.cpp` "platform settings and query defaults". |
| NMOS-14 | met | Default `false`: no browse, no mDNS, no Avahi (§4.1). |
| NMOS-15 | met | Registry killed and back empty: the node returns, `tests/integration/nmos_state.py`. |
| NMOS-16 | met | `tests/unit/test_platform.cpp` "announce addresses reject names and loopback". |
| NMOS-17 | met | Such an address exits 78, tested with the image. |
| NMOS-18 | met | `PREVIEW_WHEP_URL`, `PREVIEW_HLS_URL`. |
| NMOS-19 | not applicable | No senders. |
| NMOS-20 | met | `tests/integration/monitor.sh`, `nmos_state.py`. |
| NMOS-21 | met | `tests/integration/reopen.py` "off_on"; the other leg of the channel goes on. |
| NMOS-22 | met | IS-04, IS-05 and the own API agree, also without a sender, with `auto` and after a restart: `tests/integration/nmos_state.py`. |
| NMOS-23 | met | State `waiting`, then `running` when the flow appears; `tests/integration/monitor.sh`. |
| NMOS-24 | met | `is05.json`; tested with a killed and restarted container. |
| NMOS-25 | met | It only reads other nodes (labels from the Query API). |
| NMOS-26 | met | There are no senders, so there is no `master_enable` that stops a flow. Receivers: a wrong id is refused and changes neither `/staged` nor `/active`, single and bulk; `null` is accepted; `/active` is what the readers use. `tests/integration/nmos_state.py`. |
| NMOS-27 | met | The API answers as soon as the process listens. |
| NET-1 | met | README "Ports", also the ports of MediaMTX; the NMOS WebSocket port is `NMOS_PORT` + 1. |
| NET-2 | met | Two instances in one network namespace, tested with the image. |
| NET-3 | gap | Web, NMOS and TSL ports exit 75. A port of the built-in MediaMTX that is in use does not: it is started again and again, and `/statusz` shows it. |
| NET-4 | met | Tested on an isolated container network. The example uses the host network only because it needs no port list (README "Platform"). |
| NET-5 | met | TSL is off by default. |
| NET-6 | met | MediaMTX: RTSP, API and metrics on `127.0.0.1` (`src/ops/mediamtx.cpp`). |
| NET-7 | gap | Works behind an HTTPS proxy with `PREVIEW_WHEP_URL` and `PREVIEW_HLS_URL` set; without them the page uses the ports of the built-in MediaMTX. SHOULD: absolute paths, so no sub-path. |
| NET-8 | not applicable | No large uploads. |
| HLT-1 | met | 503 only when a media thread has not moved for 10 s; `tests/integration/liveness.py` (a thread that hangs; no inputs, no registry, a preview server that does not answer). |
| HLT-2 | met | `tests/integration/nmos_state.py`, `tests/unit/test_preview.cpp` "readyz". "Registered" means that the Query API has returned the node; after an unclean end this can still be the record of the old process. |
| HLT-3 | met | Inputs and previews are not part of it. |
| HLT-4 | gap | The NMOS port has no connection limit: about 1000 idle connections use up an open file limit of 1024, and `/livez` stops answering until they close. The web port is limited: `tests/integration/ui_slow_client.sh` (a stalled UI client, 1100 idle connections); a silent registry in `nmos_state.py`. Not measured under full GPU load. |
| HLT-5 | not applicable | The start takes about a second. |
| HLT-6 | met | README "Exit codes"; 75, 78 and 143 tested with the image. |
| SHD-1 | met | 143 after 2.4 s, node deleted; tested with the image. There is no domain to remove. |
| SHD-2 | met | `MXL_CLEANUP_ON_EXIT=true` removes nothing; `tests/integration/monitor.sh`. |
| SHD-3 | met | MediaMTX ends with the monitor; `tests/integration/monitor.sh`. |
| SHD-4 | met | 6.3 s with a silent registry and a budget of 8 s; `tests/integration/nmos_state.py`. |
| SHD-5 | met | SIGKILL and start again: same ids and connections, tested with the image. |
| SHD-6 | met | Nothing is shared between two starts but `STATE_DIR`. |
| STA-1 | met | `STATE_DIR`; `MONITOR_CONFIG_FILE` is where the user puts it. |
| STA-2 | gap | The generated `mediamtx.yml` is in `STATE_DIR` by default (`MEDIAMTX_CONFIG_PATH` moves it). |
| STA-3 | met | README "Settings": `is05.json` and the file in `MONITOR_CONFIG_FILE`. |
| STA-4 | met | Both are read before the node starts. |
| STA-5 | met | `src/util/atomicfile.cpp`. No database. |
| STA-6 | met | The connections hold only ids. A settings file can hold addresses; the environment wins over it. |
| STA-7 | met | Files of older versions are read. An `is05.json` that cannot be read is kept as `is05.json.invalid` with a log line. |
| STA-8 | not applicable | There is no library. |
| STA-9 | not applicable | There is no library. |
| STA-10 | not applicable | There is no library. |
| STA-11 | met | `tests/unit/test_platform.cpp` "a state file that cannot be written keeps the old file and the old settings". Not tested with a full volume. |
| STA-12 | not applicable | There is no playback. |
| STA-13 | not applicable | There are no secrets. |
| EXP-1 | met | `GET /api/v1/config/export` has the settings, the channels and the `connections`; an import sets the connections only with `?connections=1`. `tests/unit/test_platform.cpp` "connections in the export and the import", `tests/integration/nmos_state.py`. |
| EXP-2 | met | `POST /api/v1/config/import`; `tests/unit/test_platform.cpp` "config export and import". |
| EXP-3 | met | README "HTTP API". |
| EXP-4 | not applicable | There are no secrets. |
| EXP-5 | not applicable | There are no media files. |
| API-1 | met | README "HTTP API". There is no OpenAPI document (RECOMMENDED). |
| API-2 | met | `/api/v1/events`; `tests/integration/ui_slow_client.sh`. |
| API-3 | met | The state comes from the server over the WebSocket. |
| API-4 | not applicable | There is no token. |
| API-5 | met | `/api/v1/info`, `mxl_webrtc_monitor_info`. |
| OBS-1 | met | `src/ops/metrics.cpp`. |
| OBS-2 | met | `mxl_webrtc_monitor_`. |
| OBS-3 | met | §8. New names are only added. |
| OBS-4 | met | Channel numbers and fixed words. |
| OBS-5 | met | `mxl_webrtc_monitor_info{version}`. |
| OBS-6 | met | `mxl_webrtc_monitor_timing_trusted`. |
| OBS-7 | not applicable | No real-time scheduling. |
| OBS-8 | met | Per channel: missing and dropped grains with the reason, missing audio samples, resyncs, reopened flows. |
| OBS-9 | met | `/metrics` is made from counters in memory, on a web thread. |
| OBS-10 | met | JSON lines with a level; MediaMTX writes its own lines to the same place. SHOULD: no general rate limit for repeated errors. |
| OBS-11 | met | `src/ops/metrics.cpp`. |
| PRV-1 | met | Shared mode, `tests/integration/monitor.sh`. |
| PRV-2 | met | Own mode, `tests/integration/monitor.sh`. |
| PRV-3 | met | RTSP over TCP (§5.6). |
| PRV-4 | met | `<PREVIEW_PATH_PREFIX>/ch<n>`. |
| PRV-5 | met | The UI uses the two settings; only the built-in server is addressed by the host name of the page. |
| PRV-6 | met | One H.264 and Opus stream per channel. |
| PRV-7 | gap | SHOULD: the streams are published all the time, not only while somebody watches. |
| PRV-8 | met | MediaMTX killed: `/livez` and `/readyz` stay 200, `tests/integration/nmos_state.py`. The UI shows the error. |
| WID-1 | met | `tests/unit/test_preview.cpp` "widgets list". |
| WID-2 | met | `/widget/channel`. |
| WID-3 | met | Default `'self'`; an invalid value exits 78 (tested with the image). |
| WID-4 | met | `tests/unit/test_preview.cpp` "the widgets list: only GET, and CORS for the listed origins". |
| WID-5 | met | 400, 404, and 405 with `Allow: GET` on `/widgets`. |
| WID-6 | met | `web/src/components/WidgetPage.vue`. |
| WID-7 | gap | 320×200. It was not measured whether everything fits. |
| WID-8 | gap | The size of the targets was not measured. |
| WID-9 | met | The widget is covered with "Connection lost" and connects again (`WidgetPage.vue`, `store.js`). Not checked in a browser by a test. |
| WID-10 | met | The widget changes nothing in the monitor. |
| WID-11 | met | There is no login. |
| WID-12 | met | Only `ch` is required; the others have defaults. |
| TAL-1 | met | TSL 5.0 over UDP, and over TCP with the DLE/STX wrapper; `tests/unit/test_tally.cpp`. |
| TAL-2 | not applicable | For a vision mixer. |
| TAL-3 | not applicable | For a vision mixer. |
| TAL-4 | not applicable | For a vision mixer. |
| TAL-5 | not applicable | For a vision mixer. |
| TAL-6 | met | `TSL_UDP_PORT`, `TSL_TCP_PORT`; README "Tally (TSL)". |
| TAL-7 | not applicable | No signal is passed through. |
| SEC-1 | met | uid 1000 in the image; tested with uid 12345. |
| SEC-2 | met | Tested with all capabilities dropped and `no-new-privileges`, on the CPU. |
| SEC-3 | met | Tested with a read-only root file system; `/tmp` 16 MiB (README "Platform"). |
| SEC-4 | met | Tested with a read-only MXL root. |
| SEC-5 | not applicable | No file uploads. A request body is at most 16 MiB. |
| RES-1 | gap | CPU on a Xeon Gold 6136: README "Hardware check". Memory is not documented. |
| RES-2 | met | No fixed CPUs. |
| RES-3 | not applicable | There are no memory checks. |
| RES-4 | met | AVX2 is chosen at run time (`MONITOR_SIMD`). |
| RES-5 | met | Ordinary threads; nothing prevents exclusive CPUs. |
| RES-6 | not applicable | It writes no flows. |
| RT-1 | not applicable | No real-time scheduling. |
| RT-2 | not applicable | No real-time scheduling. |
| RT-3 | not applicable | No real-time scheduling. |
| RT-4 | not applicable | No real-time scheduling. |
| RT-5 | not applicable | No real-time scheduling. |
| GPU-1 | gap | Optional (README). The GPU memory was not measured. |
| GPU-2 | met | `ENCODER=auto`; the active encoder is in `/api/v1/channels`. |
| GPU-3 | met | A channel whose NVENC session fails takes x264 (`encoder_fallbacks_total`, README "Hardware check"). A full GPU was not tested. |
| CLS-1 | not applicable | Not a gateway. |
| CLS-2 | not applicable | Not a permanent function. |
| CLS-3 | not applicable | Not a gateway. |
| CLS-4 | not applicable | Not a gateway. |
| CLS-5 | not applicable | Not a gateway. |
| CLS-6 | not applicable | Not a replication agent. |
| REL-1 | met | A version tag that exists is never pushed again, and only the full version is a tag (`.github/workflows/container.yaml`). |
| REL-2 | met | `CHANGELOG.md`. |
| REL-3 | met | `.github/workflows/container.yaml`, `docker/Dockerfile`. |
| REL-4 | met | For a tag, all unit and integration tests of `ci.yaml` run before the image is built (`.github/workflows/container.yaml`). It runs for the first time with the next release. |
| REL-5 | met | `tests/integration/monitor.sh`, `nmos_state.py`. There is no own domain. |
| REL-6 | met | README, `CHANGELOG.md`, `LICENSE`, `THIRD_PARTY_LICENSES.md` (the texts are in the image, `docker/licenses.sh`), `deploy/`. The Go modules in MediaMTX are not listed one by one. |
| REL-7 | met | Examples use neutral names. The history of the repository is not rewritten. |
| REL-8 | gap | The release has tag, image digest, MXL commit, notes and the test run. Rollback and hardware tests are not listed for every release. |
| REL-9 | met | In `CHANGELOG.md`. |
| PLT-1 | not applicable | For the platform. |
| PLT-2 | not applicable | For the platform. |
| PLT-3 | not applicable | For the platform. |
| PLT-4 | not applicable | For the platform. |
| PLT-5 | not applicable | For the platform. |
| PLT-6 | not applicable | For the platform. |
| PLT-7 | not applicable | For the platform. |
| PLT-8 | not applicable | For the platform. |
| PLT-9 | not applicable | For the platform. |
| PLT-10 | not applicable | For the platform. |
| PLT-11 | not applicable | For the platform. |
