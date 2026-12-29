#include "doctest/doctest.h"

#include "channel/book.hpp"
#include "config/config.hpp"
#include "config/store.hpp"
#include "nmos/connections.hpp"
#include "ops/api.hpp"
#include "ops/httpserver.hpp"
#include "ops/mediamtx.hpp"
#include "ops/metrics.hpp"
#include "util/httpclient.hpp"
#include "util/jsonutil.hpp"

#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <sstream>
#include <thread>

TEST_CASE("mediamtx version comes from its info api")
{
    CHECK(mwm::mediamtxVersionFromInfo(R"({"version":"v1.21.1","started":"2026-10-04T08:08:39Z"})") == "1.21.1");
    CHECK(mwm::mediamtxVersionFromInfo(R"({"version":"1.20.1"})") == "1.20.1");
    CHECK(mwm::mediamtxVersionFromInfo(R"({"started":"x"})").empty());
    CHECK(mwm::mediamtxVersionFromInfo("not json").empty());
}

TEST_CASE("mediamtx path list gives each channel's stream state")
{
    auto const paths = mwm::mediamtxPathsFromList(
        R"({"itemCount":3,"items":[{"name":"studio/mon/ch1","ready":true,"tracks":["Opus","H264"],"readers":[{"type":"webRTCSession","id":"a"},{"type":"hlsMuxer","id":"b"},{"type":"webRTCSession","id":"c"}]},)"
        R"({"name":"studio/mon/ch12","ready":false,"tracks":[],"readers":[]},{"name":"other","ready":true},{"name":"studio/mon/chx","ready":true},)"
        R"({"name":"ch3","ready":true},{"name":"studio/mon2/ch4","ready":true},{"name":"studio/mon/ch123","ready":true}]})",
        "studio/mon");
    REQUIRE(paths.size() == 2);
    CHECK(paths[0].channel == 1);
    CHECK(paths[0].ready);
    CHECK(paths[0].tracks == std::vector<std::string>{"Opus", "H264"});
    CHECK(paths[0].webrtc == 2);
    CHECK(paths[0].hls == 1);
    CHECK(paths[1].channel == 12);
    CHECK_FALSE(paths[1].ready);
    CHECK(paths[1].tracks.empty());
    CHECK(mwm::mediamtxPathsFromList("not json", "studio/mon").empty());
    CHECK(mwm::mediamtxPathsFromList(R"({"items":{}})", "studio/mon").empty());
}

TEST_CASE("json: at most 64 open brackets")
{
    auto const error = [](std::string const& text) {
        std::string err;
        mwm::json::parse(text, &err);
        return err;
    };
    CHECK(error(std::string(64, '[') + std::string(64, ']')).empty());
    CHECK_FALSE(error(std::string(65, '[') + std::string(65, ']')).empty());
    CHECK_FALSE(error(std::string(100000, '[')).empty());
    std::string objects;
    for (int i = 0; i < 60000; ++i)
    {
        objects += "{\"a\":";
    }
    CHECK_FALSE(error(objects).empty());
    CHECK(error("[\"" + std::string(1000, '[') + "\\\"" + std::string(1000, '{') + "\"]").empty());
}

TEST_CASE("chunked http bodies are joined")
{
    CHECK(mwm::decodeChunked("7\r\n{\"a\":1,\r\n6\r\n\"b\":2}\r\n0\r\n\r\n") == "{\"a\":1,\"b\":2}");
    CHECK(mwm::decodeChunked("1a;ext=1\r\nabcdefghijklmnopqrstuvwxyz\r\n0\r\n\r\n") == "abcdefghijklmnopqrstuvwxyz");
    CHECK(mwm::decodeChunked("zz\r\nabc").empty());
    CHECK(mwm::decodeChunked("10\r\nshort").empty());
}

TEST_CASE("mediamtx.yml is replaced in one step and only when it changes")
{
    auto const dir = std::filesystem::temp_directory_path() / "mwm-mediamtx-write";
    std::filesystem::remove_all(dir);
    auto cfg = mwm::parseConfig({{"MONITOR_PUBLIC_IP", "10.1.2.3"}});
    cfg.mediamtx_config_path = (dir / "mediamtx.yml").string();
    std::string error;
    REQUIRE(mwm::writeMediamtxConfig(cfg, &error));
    std::ifstream first(cfg.mediamtx_config_path);
    std::string const text((std::istreambuf_iterator<char>(first)), std::istreambuf_iterator<char>());
    CHECK(text == mwm::renderMediamtxConfig(cfg));
    CHECK_FALSE(std::filesystem::exists(cfg.mediamtx_config_path + ".tmp"));
    // Unchanged content: the file is not touched (MediaMTX would reload on every start).
    auto const stamp = std::filesystem::last_write_time(cfg.mediamtx_config_path);
    std::filesystem::last_write_time(cfg.mediamtx_config_path, stamp - std::chrono::hours(1));
    REQUIRE(mwm::writeMediamtxConfig(cfg, &error));
    CHECK(std::filesystem::last_write_time(cfg.mediamtx_config_path) == stamp - std::chrono::hours(1));
    std::filesystem::remove_all(dir);
}

TEST_CASE("announce addresses reject names and loopback")
{
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "127.0.0.1"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "0.0.0.0"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "monitor.example"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"NMOS_HOST_ADDRESS", "::1"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"NMOS_HOST_ADDRESS", "::"}}), mwm::ConfigError);

    auto const aliased = mwm::parseConfig({{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}});
    CHECK(aliased.monitor_public_ip == "10.1.2.3");
    CHECK(aliased.nmos_host_address == "10.1.2.3");

    auto const split = mwm::parseConfig({{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"NMOS_HOST_ADDRESS", "10.9.9.9"}});
    CHECK(split.monitor_public_ip == "10.1.2.3");
    CHECK(split.nmos_host_address == "10.9.9.9");
}

TEST_CASE("platform settings and query defaults")
{
    auto const cfg = mwm::parseConfig({
        {"HOST_ID", "host"},
        {"MONITOR_PUBLIC_IP", "10.1.2.3"},
        {"NMOS_REGISTRY_ADDRESS", "10.0.0.8"},
        {"NMOS_REGISTRY_PORT", "4000"},
        {"NMOS_LABEL", "studio-a"},
        {"NMOS_TAGS", R"({"urn:x-example:production":["studio-a"],"urn:x-example:function":["mv1"]})"},
        {"STATE_DIR", "/tmp/mwm-state/"},
        {"SHUTDOWN_TIMEOUT_S", "12"},
        {"MXL_CLEANUP_ON_EXIT", "true"},
    });
    CHECK(cfg.queryHost() == "10.0.0.8");
    CHECK(cfg.queryPort() == 4001);
    CHECK(cfg.nmos_query_port == 0);
    CHECK(mwm::nodeLabel(cfg) == "studio-a");
    CHECK(mwm::deviceLabel(cfg) == "studio-a WebRTC Monitor");
    CHECK(cfg.nmos_tags.at("urn:x-example:function").at(0) == "mv1");
    CHECK(cfg.state_dir == "/tmp/mwm-state");
    CHECK(cfg.shutdown_timeout_s == 12);
    CHECK(cfg.mxl_cleanup_on_exit);
    CHECK(cfg.mediamtx_config_path == "/tmp/mwm-state/mediamtx.yml");
    CHECK(cfg.mediamtx_metrics_port == 0);
    CHECK(mwm::configToMap(cfg).at("NMOS_QUERY_PORT") == "4001");
    CHECK(mwm::configToMap(cfg).at("MXL_CLEANUP_ON_EXIT") == "true");

    auto const explicitQuery = mwm::parseConfig({
        {"MONITOR_PUBLIC_IP", "10.1.2.3"},
        {"NMOS_QUERY_ADDRESS", "10.0.0.9"},
        {"NMOS_QUERY_PORT", "4500"},
        {"MEDIAMTX_METRICS_PORT", "9100"},
        {"MEDIAMTX_CONFIG_PATH", "/tmp/custom.yml"},
        {"STATE_DIR", "/tmp/other"},
    });
    CHECK(explicitQuery.queryHost() == "10.0.0.9");
    CHECK(explicitQuery.queryPort() == 4500);
    CHECK(explicitQuery.mediamtx_metrics_port == 9100);
    CHECK(explicitQuery.mediamtx_config_path == "/tmp/custom.yml");
    auto const yml = mwm::renderMediamtxConfig(explicitQuery);
    CHECK(yml.find("metricsAddress: 127.0.0.1:9100") != std::string::npos);
    CHECK(yml.find("rtspTransports: [tcp]\n") != std::string::npos);
    CHECK(yml.find("10.1.2.3") != std::string::npos);

    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"NMOS_TAGS", "[]"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"STATE_DIR", "relative"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"SHUTDOWN_TIMEOUT_S", "0"}}), mwm::ConfigError);
}

TEST_CASE("unknown environment variables are ignored")
{
    char const* envp[] = {"NMOS_LABEL=Cam", "MXL_OUTPUT_DOMAIN_DIR=/Volumes/mxl/out", "MXL_OUTPUT_DOMAIN_ID=abc", "NOT_OURS=1", nullptr};
    auto const values = mwm::environmentValues(envp);
    CHECK(values.at("NMOS_LABEL") == "Cam");
    CHECK(values.count("MXL_OUTPUT_DOMAIN_DIR") == 0);
    CHECK(values.count("MXL_OUTPUT_DOMAIN_ID") == 0);
    CHECK(values.count("NOT_OURS") == 0);
    auto const cfg = mwm::parseConfig(values);
    CHECK(cfg.nmos_label == "Cam");
}

TEST_CASE("config export and import")
{
    auto const path = std::string("/tmp/mwm-platform-import.json");
    std::filesystem::remove(path);
    auto cfg = mwm::parseConfig({{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"MONITOR_CONFIG_FILE", path}, {"MONITOR_CHANNELS", "1"},
        {"CH1_VIDEO_LABEL", "PGM"}});
    std::string err;
    auto const exported = mwm::json::parse(mwm::exportConfigDocument(cfg), &err);
    REQUIRE(err.empty());
    auto const& root = exported.get<picojson::object>();
    CHECK(root.at("secrets_included").get<bool>() == false);
    CHECK(static_cast<int>(root.at("version").get<double>()) == 1);
    CHECK(root.at("settings").get<picojson::object>().at("CH1_VIDEO_LABEL").get<std::string>() == "PGM");
    CHECK(root.at("settings").get<picojson::object>().at("NMOS_HOST_ADDRESS").get<std::string>() == "10.1.2.3");

    std::map<std::string, mwm::ValueOrigin> origin;
    origin["WEB_PORT"] = mwm::ValueOrigin::Env;
    auto store = std::make_shared<mwm::ConfigStore>(cfg, origin, std::map<std::string, std::string>{});
    auto book = std::make_shared<mwm::ChannelBook>(cfg);
    mwm::Api api(store, book);
    mwm::HttpRequest request;
    request.method = "POST";
    request.path = "/api/v1/config/import";
    request.body = R"({"version":1,"secrets_included":false,"settings":{"WEB_PORT":"9000","CH1_VIDEO_LABEL":"Imported"},"channels":[{"index":1,"audio_label":"Desk"}]})";
    auto const response = api.handle(request);
    CHECK(response.status == 200);
    auto const updated = store->get();
    CHECK(updated.web_port == 8100);
    CHECK(updated.channels[0].video_label == "Imported");
    CHECK(updated.channels[0].audio_label == "Desk");
    CHECK(std::filesystem::is_regular_file(path));

    request.body = R"({"version":2,"settings":{}})";
    CHECK(api.handle(request).status == 400);

    auto const bare = mwm::parseConfig({{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}});
    mwm::Api bareApi(std::make_shared<mwm::ConfigStore>(bare, std::map<std::string, mwm::ValueOrigin>{}, std::map<std::string, std::string>{}),
        std::make_shared<mwm::ChannelBook>(bare));
    request.body = R"({"version":1,"settings":{"LOG_LEVEL":"debug"}})";
    CHECK(bareApi.handle(request).status == 409);

    mwm::HttpRequest get;
    get.method = "GET";
    get.path = "/api/v1/config/export";
    auto const exportedResponse = api.handle(get);
    CHECK(exportedResponse.status == 200);
    CHECK(exportedResponse.body.find("\"secrets_included\":false") != std::string::npos);
}

TEST_CASE("connections in the export and the import")
{
    auto const path = std::string("/tmp/mwm-connections-import.json");
    std::filesystem::remove(path);
    auto const domain = std::string("aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa");
    auto const flow = std::string("bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb");
    auto const cfg = mwm::parseConfig({{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"MONITOR_CONFIG_FILE", path}, {"MONITOR_CHANNELS", "2"}});
    auto book = std::make_shared<mwm::ChannelBook>(cfg);
    auto store = std::make_shared<mwm::ConfigStore>(cfg, std::map<std::string, mwm::ValueOrigin>{}, std::map<std::string, std::string>{});
    mwm::Api api(store, book);
    std::vector<std::string> set;
    std::string refused;
    api.setConnect([&](std::vector<mwm::ChannelRoute> const& routes) {
        for (auto const& [channel, kind, route] : routes)
        {
            set.push_back(std::to_string(channel) + (kind == mwm::LegKind::Video ? " video " : " audio ") + (route.master_enable ? "on " : "off ") + route.flow_id);
            book->setRoute(channel, kind, route.master_enable, route.domain_id, route.flow_id, route.sender_id);
        }
        return refused;
    });
    auto const call = [&](std::string const& method, std::string const& what, std::string const& query, std::string const& body) {
        mwm::HttpRequest request;
        request.method = method;
        request.path = "/api/v1/config" + what;
        request.query = query;
        request.body = body;
        return api.handle(request);
    };
    book->setRoute(1, mwm::LegKind::Video, true, domain, flow, "");
    auto const exported = call("GET", "/export", "", "").body;
    CHECK(exported.find("\"connections\":{\"channels\":[{\"audio\":{\"master_enable\":false,") != std::string::npos);
    CHECK(exported.find("\"mxl_flow_id\":\"" + flow + "\"") != std::string::npos);
    CHECK(call("GET", "", "", "").body.find("\"connections\"") == std::string::npos);

    // Without the parameter (or with one that only looks like it) the connections stay.
    book->setRoute(1, mwm::LegKind::Video, false, "", "", "");
    CHECK(call("POST", "/import", "", exported).status == 200);
    CHECK(call("POST", "/import", "connections=10", exported).status == 200);
    CHECK(set.empty());

    // With it: only what differs. A receiver that is not in the document is disconnected.
    book->setRoute(2, mwm::LegKind::Audio, true, domain, flow, "");
    CHECK(call("POST", "/import", "connections=1", exported).status == 200);
    CHECK(set == std::vector<std::string>{"1 video on " + flow, "2 audio off "});
    set.clear();
    CHECK(call("POST", "/import", "connections=true", exported).status == 200);
    CHECK(set.empty());
    CHECK(call("POST", "/import", "connections=1", R"({"version":1,"settings":{},"connections":{"channels":[]}})").status == 200);
    CHECK(set == std::vector<std::string>{"1 video off " + flow});
    std::ifstream file(path);
    std::stringstream saved;
    saved << file.rdbuf();
    CHECK(saved.str().find("\"connections\"") == std::string::npos);

    // Wrong connections: 400, and neither they nor the settings are taken.
    set.clear();
    for (std::string const wrong : {R"("x":1)", R"("connections":5)", R"("connections":{})", R"("connections":{"channels":[5]})",
             R"("connections":{"channels":[{"index":1.5}]})", R"("connections":{"channels":[{"index":1},{"index":1}]})",
             R"("connections":{"channels":[{"index":1,"video":{}}]})", R"("connections":{"channels":[{"index":1,"video":{"master_enable":"yes"}}]})",
             R"("connections":{"channels":[{"index":1,"video":{"master_enable":true,"mxl_flow_id":"flow"}}]})",
             R"("connections":{"channels":[{"index":1,"audio":{"master_enable":true,"sender_id":5}}]})"})
    {
        CAPTURE(wrong);
        CHECK(call("POST", "/import", "connections=1", R"({"version":1,"settings":{"CH1_VIDEO_LABEL":"New"},)" + wrong + "}").status == 400);
    }
    CHECK(set.empty());
    CHECK(store->get().channels[0].video_label != "New");

    refused = "channel 1 video";
    auto const partly = call("POST", "/import", "connections=1", exported);
    CHECK(partly.status == 500);
    CHECK(partly.body.find("channel 1 video") != std::string::npos);
}

TEST_CASE("the web server stops only when no request is handled any more")
{
    // The handler uses what main destroys after stop().
    mwm::HttpServer server;
    std::atomic<bool> begun{false};
    std::atomic<bool> done{false};
    server.setHandler([&](mwm::HttpRequest const&) {
        begun = true;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        done = true;
        return mwm::HttpResponse{};
    });
    REQUIRE(server.start(0));
    int status = 0;
    std::thread client([&] { status = mwm::httpGet("http://127.0.0.1:" + std::to_string(server.port()) + "/", 2000).status; });
    while (!begun)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    server.stop();
    CHECK(done);
    client.join();
    CHECK(status == 200); // the reply still went out
}

TEST_CASE("is05 connection state survives a restart")
{
    auto const cfg = mwm::parseConfig(
        {{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"STATE_DIR", "/tmp/mwm-is05-state"}, {"MONITOR_CHANNELS", "1"}});
    std::filesystem::remove_all(cfg.state_dir);
    mwm::ChannelBook book(cfg);
    book.setRoute(1, mwm::LegKind::Video, true, "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa", "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb", "sender-1");
    book.setRoute(1, mwm::LegKind::Audio, false, "", "", "");
    mwm::saveConnections(cfg, book);

    mwm::ChannelBook loaded(cfg);
    mwm::loadConnections(cfg, loaded);
    auto const video = loaded.route(1, mwm::LegKind::Video);
    CHECK(video.master_enable);
    CHECK(video.domain_id == "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa");
    CHECK(video.flow_id == "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb");
    CHECK(video.sender_id == "sender-1");
    CHECK(loaded.route(1, mwm::LegKind::Audio).master_enable == false);

    {
        std::ofstream out(cfg.state_dir + "/is05.json", std::ios::trunc);
        out << "{not json";
    }
    mwm::ChannelBook ignored(cfg);
    mwm::loadConnections(cfg, ignored);
    CHECK(ignored.route(1, mwm::LegKind::Video).master_enable == false);
    CHECK(std::filesystem::exists(cfg.state_dir + "/is05.json.invalid")); // kept for whoever has to look

    // The label of a sender that the channel no longer has is not shown.
    book.setSourceLabel(1, "sender-0", "Camera 0");
    CHECK(book.snapshot().at(0).source_label.empty());

    // Switched off without a sender: the one before is forgotten, and so is its label.
    book.setSourceLabel(1, book.route(1, mwm::LegKind::Video).sender_id, "Camera 1");
    book.setRoute(1, mwm::LegKind::Video, false, "", "", "");
    CHECK(book.route(1, mwm::LegKind::Video).sender_id.empty());
    CHECK(book.snapshot().at(0).source_label.empty());
}

TEST_CASE("a state file that cannot be written keeps the old file and the old settings")
{
    std::string const path = "/tmp/mwm-full-disk.json";
    std::filesystem::remove_all(path + ".tmp");
    auto const cfg = mwm::parseConfig({{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"MONITOR_CONFIG_FILE", path}, {"MONITOR_CHANNELS", "1"}});
    mwm::ConfigStore store(cfg, {{"MONITOR_CONFIG_FILE", mwm::ValueOrigin::Env}}, {});
    store.updateFile({{"CH1_VIDEO_LABEL", "PGM"}}, nullptr);
    std::filesystem::create_directory(path + ".tmp"); // the temporary file cannot be made
    CHECK_THROWS_AS(store.updateFile({{"CH1_VIDEO_LABEL", "PVW"}}, nullptr), mwm::ConfigError);
    CHECK(store.get().channels[0].video_label == "PGM");
    CHECK(mwm::loadConfigFile(path, nullptr).at("CH1_VIDEO_LABEL") == "PGM");
    std::filesystem::remove_all(path + ".tmp");
}

TEST_CASE("livez names a stalled media thread; channels show a label used twice")
{
    auto const cfg = mwm::parseConfig({{"HOST_ID", "host"}, {"MONITOR_PUBLIC_IP", "10.1.2.3"}, {"MONITOR_CHANNELS", "3"}, {"CH1_VIDEO_LABEL", "PGM"}, {"CH3_VIDEO_LABEL", "PGM"}});
    auto book = std::make_shared<mwm::ChannelBook>(cfg);
    book->setMissingSamples(2, 480);
    mwm::Api api(std::make_shared<mwm::ConfigStore>(cfg, std::map<std::string, mwm::ValueOrigin>{}, std::map<std::string, std::string>{}), book);
    std::string stalled;
    api.setStalledThread([&] { return stalled; });
    mwm::HttpRequest get;
    get.method = "GET";
    get.path = "/livez";
    CHECK(api.handle(get).status == 200);
    stalled = "channel 2 video";
    CHECK(api.handle(get).status == 503);
    CHECK(api.handle(get).body.find("channel 2 video") != std::string::npos);

    std::string err;
    auto const root = mwm::json::parse(api.eventsJson(), &err);
    REQUIRE(err.empty());
    std::vector<bool> same;
    for (auto const& channel : root.get<picojson::object>().at("channels").get<picojson::array>())
    {
        same.push_back(channel.get<picojson::object>().at("label_duplicate").get<bool>());
    }
    CHECK(same == std::vector<bool>{true, false, true});

    auto const metrics = mwm::renderMetrics(cfg, book->snapshot(), "", "", "", {}, {}, "own");
    CHECK(metrics.find("# TYPE mxl_webrtc_monitor_input_missing_samples_total counter\n") != std::string::npos);
    CHECK(metrics.find("mxl_webrtc_monitor_input_missing_samples_total{input=\"2\"} 480\n") != std::string::npos);
}
