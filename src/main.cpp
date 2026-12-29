#include "channel/book.hpp"
#include "config/config.hpp"
#include "config/store.hpp"
#include "media/engine.hpp"
#include "media/v210.hpp"
#include "nmos/connections.hpp"
#include "nmos/node.hpp"
#include "ops/api.hpp"
#include "ops/child.hpp"
#include "ops/httpserver.hpp"
#include "ops/mediamtx.hpp"
#include "ops/metrics.hpp"
#include "tally/tsl.hpp"
#include "util/clock.hpp"
#include "util/httpclient.hpp"
#include "util/jsonutil.hpp"
#include "util/logging.hpp"
#include "util/net.hpp"
#include "version.hpp"

#include <mxl/mxl.h>

#include <gst/gst.h>

#include <atomic>
#include <chrono>
#include <csignal>
#include <filesystem>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <thread>
#include <unistd.h>

#if defined(MWM_HAS_UI)
#include "ops/webui_generated.hpp"
#endif

extern char** environ;

namespace
{
std::atomic<bool> gStop{false};

void onSignal(int)
{
    gStop = true;
}

void onAlarm(int)
{
    std::_Exit(143);
}

std::string mxlVersion()
{
    mxlVersionType version{};
    if (mxlGetVersion(&version) == MXL_STATUS_OK && version.full != nullptr)
    {
        return version.full;
    }
    return mwm::kMxlPin;
}

// False when the MediaMTX API does not answer.
bool refreshViewers(mwm::Config const& cfg, mwm::ChannelBook& book)
{
    // Shared mode without MEDIAMTX_API_URL: no API to ask.
    if (cfg.mediamtx_api_url.empty())
    {
        return false;
    }
    auto const response = mwm::httpGet(cfg.mediamtx_api_url + "/v3/paths/list", 700);
    if (response.status != 200)
    {
        return false;
    }
    // A channel without a path has no stream in MediaMTX (the path goes when its publisher does).
    std::vector<bool> seen(static_cast<std::size_t>(cfg.monitor_channels) + 1, false);
    for (auto const& path : mwm::mediamtxPathsFromList(response.body, cfg.preview_path_prefix))
    {
        if (path.channel < 1 || path.channel > cfg.monitor_channels)
        {
            continue;
        }
        seen[static_cast<std::size_t>(path.channel)] = true;
        book.setViewers(path.channel, path.webrtc, path.hls);
        book.setMediamtxPath(path.channel, path.ready, path.tracks);
    }
    for (int index = 1; index <= cfg.monitor_channels; ++index)
    {
        if (!seen[static_cast<std::size_t>(index)])
        {
            book.setViewers(index, 0, 0);
            book.setMediamtxPath(index, false, {});
        }
    }
    return true;
}

// One warning per label that several channels get.
void warnDuplicateLabels(mwm::Config const& cfg, std::map<std::string, std::set<int>>& known)
{
    auto const now = mwm::duplicateLabels(cfg);
    for (auto const& [label, channels] : now)
    {
        auto const before = known.find(label);
        if (before != known.end() && before->second == channels)
        {
            continue;
        }
        std::string list;
        for (int const channel : channels)
        {
            list += (list.empty() ? "" : ",") + std::to_string(channel);
        }
        mwm::log::warn("channel_label_duplicate", {{"label", label}, {"channels", list}});
    }
    known = now;
}

void refreshLabels(mwm::Config const& cfg, mwm::ChannelBook& book)
{
    if (cfg.nmos_registry_address.empty())
    {
        return;
    }
    auto const views = book.snapshot();
    for (auto const& view : views)
    {
        if (view.video.sender_id.empty())
        {
            continue;
        }
        if (gStop)
        {
            return;
        }
        auto const url = "http://" + cfg.queryHost() + ":" + std::to_string(cfg.queryPort()) + "/x-nmos/query/v1.3/senders/" + view.video.sender_id;
        auto const response = mwm::httpGet(url, 700);
        if (response.status != 200)
        {
            continue;
        }
        std::string err;
        auto const root = mwm::json::parse(response.body, &err);
        auto const label = mwm::json::fieldString(root, "label");
        if (!label.empty())
        {
            book.setSourceLabel(view.settings.index, view.video.sender_id, label);
        }
    }
}
} // namespace

int main(int argc, char** argv)
{
    (void)argc;
    (void)argv;
    auto const env = mwm::environmentValues(environ);
    std::map<std::string, std::string> fileValues;
    auto const fileIt = env.find("MONITOR_CONFIG_FILE");
    try
    {
        if (fileIt != env.end() && !fileIt->second.empty())
        {
            fileValues = mwm::loadConfigFile(fileIt->second, nullptr);
            fileValues["MONITOR_CONFIG_FILE"] = fileIt->second;
        }
        std::map<std::string, mwm::ValueOrigin> origin;
        auto cfg = mwm::loadLayered(fileValues, env, {}, &origin);
        if (fileIt != env.end())
        {
            cfg.config_file = fileIt->second;
        }
        mwm::log::setLevel(cfg.log_level);
        // Before anything starts: a container's first process ignores a signal it has no handler for.
        std::signal(SIGINT, onSignal);
        std::signal(SIGTERM, onSignal);
        std::signal(SIGALRM, onAlarm);
        // MONITOR_SIMD picks the preview conversion's code (auto, avx2 or scalar).
        auto const simd = mwm::applySimdEnvironment();
        if (!simd.warning.empty())
        {
            mwm::log::warn("simd_fallback", {{"requested", simd.requested}, {"reason", simd.warning}});
        }
        mwm::log::info("simd", {{"preview", mwm::simdName(simd.level)}, {"requested", simd.requested}, {"cpu_avx2", mwm::cpuHasAvx2() ? "true" : "false"}});
        std::error_code stateEc;
        std::filesystem::create_directories(cfg.state_dir, stateEc);
        if (stateEc)
        {
            mwm::log::error("state_dir_failed", {{"path", cfg.state_dir}, {"error", stateEc.message()}});
            return 75;
        }
        std::string configError;
        if (!mwm::writeMediamtxConfig(cfg, &configError))
        {
            mwm::log::error("mediamtx_config_failed", {{"error", configError}});
            return 75;
        }
        mwm::log::info("startup", {{"version", mwm::kVersion}, {"host_id", cfg.host_id}, {"channels", std::to_string(cfg.monitor_channels)},
                                      {"preview", cfg.previewShared() ? "shared" : "own"}, {"publish_url", cfg.publishUrl()},
                                      {"path_prefix", cfg.preview_path_prefix}});
        // Own mode: the image's MediaMTX runs as a child with the generated config. Shared mode starts
        // none (the config is still written, for a 1.2.0-style sidecar).
        mwm::ChildProcess mediamtx("mediamtx");
        if (!cfg.previewShared())
        {
            mediamtx.start({"mediamtx", cfg.mediamtx_config_path});
        }
        auto store = std::make_shared<mwm::ConfigStore>(cfg, origin, fileValues);
        auto book = std::make_shared<mwm::ChannelBook>(cfg);
        mwm::loadConnections(cfg, *book);
        mwm::MediaHost media(cfg, *book);
        mwm::NmosNode nmos(cfg, *book);
        mwm::Api api(store, book);
        gst_init(nullptr, nullptr);
        mwm::ServiceInfo info;
        info.version = mwm::kVersion;
        info.mxl_version = mxlVersion();
        info.nmos_cpp = mwm::kNmosPin;
        info.gstreamer = gst_version_string();
        info.mediamtx = mwm::kMediamtxPin;
        info.encoder_available = media.encoderAvailable();
        info.simd = mwm::simdName(simd.level);
        api.setInfo(info);
#if defined(MWM_HAS_UI)
        api.setIndexPage(std::string(mwm::webui::indexHtml()));
#endif
        // MXL counts in TAI: with a wrong kernel offset this host's grain indexes do not fit those of others.
        auto const taiOffset = mwm::taiOffsetSeconds();
        bool const timingTrusted = taiOffset == mwm::kTaiUtcOffsetS;
        if (!timingTrusted)
        {
            mwm::log::error("timing_untrusted", {{"tai_offset_s", std::to_string(taiOffset)}, {"expected_s", std::to_string(mwm::kTaiUtcOffsetS)}});
        }
        // Written by the poll thread below: /readyz and /metrics never wait for another system.
        bool const useRegistry = cfg.nmos_enable && !cfg.nmos_registry_address.empty();
        std::atomic<mwm::Registration> registration{useRegistry ? mwm::Registration::Never : mwm::Registration::NotUsed};
        std::atomic<bool> mediamtxReachable{cfg.previewShared()};
        api.setMetrics([store, book, &media, &registration, timingTrusted, shared = cfg.previewShared()] {
            auto const current = store->get();
            return mwm::renderMetrics(current, book->snapshot(), mxlVersion(), gst_version_string(), media.encoderAvailable(), media.latency(), media.fallbacks(),
                shared ? "shared" : "own", registration.load(), timingTrusted);
        });
        api.setRegistration([&] { return registration.load(); });
        api.setTimingTrusted(timingTrusted);
        api.setMediamtxReachable([&] { return mediamtxReachable.load(); });
        api.setMediamtxVersion([cfg] {
            if (cfg.mediamtx_api_url.empty())
            {
                return std::string{};
            }
            auto const response = mwm::httpGet(cfg.mediamtx_api_url + "/v3/info", 500);
            return response.status == 200 ? mwm::mediamtxVersionFromInfo(response.body) : std::string{};
        });
        if (!cfg.previewShared())
        {
            api.setMediamtxProcess([&mediamtx] { return mwm::ProcessState{mediamtx.running(), mediamtx.restarts()}; });
        }
        api.setStalledThread([&media] { return gStop ? std::string{} : media.stalledThread(); });
        api.setConnect([&nmos](std::vector<mwm::ChannelRoute> const& routes) { return nmos.connect(routes); });
        api.setNmosSummary([&] { return nmos.summary(); });
        mwm::HttpServer server;
        server.setHandler([&](mwm::HttpRequest const& request) { return api.handle(request); });
        if (!server.start(cfg.web_port))
        {
            mwm::log::error("http_bind_failed", {{"port", std::to_string(cfg.web_port)}});
            return 75;
        }
        mwm::TslListener tsl;
        if (cfg.tsl_enable)
        {
            std::vector<mwm::log::Field> const ports{{"udp", std::to_string(cfg.tsl_udp_port)}, {"tcp", std::to_string(cfg.tsl_tcp_port)}};
            if (!tsl.start(cfg, *book))
            {
                mwm::log::error("tsl_bind_failed", ports);
                server.stop();
                return 75;
            }
            mwm::log::info("tsl_listening", ports);
        }
        // nmos-cpp does not report a port that it cannot bind: the node would register with the API of another process.
        if (cfg.nmos_enable && !(mwm::portFree(cfg.nmos_port) && mwm::portFree(cfg.nmos_port + 1)))
        {
            mwm::log::error("nmos_bind_failed", {{"port", std::to_string(cfg.nmos_port)}, {"websocket_port", std::to_string(cfg.nmos_port + 1)}});
            tsl.stop();
            server.stop();
            return 75;
        }
        media.start();
        try
        {
            nmos.start();
        }
        catch (std::exception const& ex)
        {
            mwm::log::error("nmos_start_failed", {{"error", ex.what()}});
            media.stop();
            server.stop();
            return 75;
        }
        // The registry and MediaMTX are asked on a thread of their own: one that does not answer must not
        // hold up the updates of the web UI or the stop.
        std::thread poll([&] {
            while (!gStop)
            {
                if (useRegistry)
                {
                    bool const now = nmos.registered();
                    if (now || registration.load() != mwm::Registration::Never)
                    {
                        registration.store(now ? mwm::Registration::Registered : mwm::Registration::Lost);
                    }
                }
                // The MediaMTX API and the path prefix of the start; the registry may change.
                bool const reachable = refreshViewers(cfg, *book);
                mediamtxReachable.store(cfg.previewShared() || reachable);
                refreshLabels(store->get(), *book);
                for (int i = 0; i < 50 && !gStop; ++i)
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(20));
                }
            }
        });
        std::map<std::string, std::set<int>> sameLabels;
        std::string stalled;
        auto nextBroadcast = std::chrono::steady_clock::now();
        while (!gStop)
        {
            auto const now = std::chrono::steady_clock::now();
            if (now >= nextBroadcast)
            {
                server.broadcast(api.eventsJson());
                warnDuplicateLabels(store->get(), sameLabels);
                if (auto const thread = media.stalledThread(); thread != stalled)
                {
                    thread.empty() ? mwm::log::warn("media_thread_moves_again", {{"thread", stalled}}) : mwm::log::error("media_thread_stalled", {{"thread", thread}});
                    stalled = thread;
                }
                nextBroadcast = now + std::chrono::milliseconds(100);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        ::alarm(static_cast<unsigned>(cfg.shutdown_timeout_s));
        // At the same time: a preview server that does not answer holds up media.stop(), and the node still has to leave the registry.
        std::thread leaveRegistry([&nmos] { nmos.stop(); });
        media.stop();
        if (cfg.mxl_cleanup_on_exit)
        {
            mwm::log::info("mxl_cleanup_skipped", {{"reason", "monitor owns no output domain"}});
        }
        leaveRegistry.join();
        poll.join();
        tsl.stop();
        server.stop();
        mediamtx.stop();
        ::alarm(0);
        return 143;
    }
    catch (mwm::ConfigError const& ex)
    {
        std::cerr << "{\"level\":\"error\",\"event\":\"invalid_config\",\"error\":\"" << mwm::log::jsonEscape(ex.what()) << "\"}\n";
        return 78;
    }
    catch (std::exception const& ex)
    {
        std::cerr << "{\"level\":\"error\",\"event\":\"fatal\",\"error\":\"" << mwm::log::jsonEscape(ex.what()) << "\"}\n";
        return 75;
    }
}
