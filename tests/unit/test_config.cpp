#include "doctest/doctest.h"

#include "config/config.hpp"

#include <fstream>

TEST_CASE("config defaults and precedence")
{
    auto const defaults = mwm::parseConfig({});
    CHECK(defaults.monitor_channels == 4);
    CHECK(defaults.web_port == 8100);
    CHECK(defaults.nmos_port == 3242);
    CHECK(defaults.encoder == "auto");
    CHECK(defaults.nmos_dns_sd == false);
    CHECK(defaults.channels.size() == 4);
    CHECK(defaults.channels[0].video_label == "Monitor 1 Video");

    std::map<std::string, std::string> file{{"WEB_PORT", "9000"}, {"MONITOR_CHANNELS", "2"}, {"ENCODER", "x264"}};
    std::map<std::string, std::string> env{{"WEB_PORT", "9001"}};
    std::map<std::string, mwm::ValueOrigin> origin;
    auto const layered = mwm::loadLayered(file, env, {}, &origin);
    CHECK(layered.web_port == 9001);
    CHECK(layered.monitor_channels == 2);
    CHECK(layered.encoder == "x264");
    CHECK(origin.at("WEB_PORT") == mwm::ValueOrigin::Env);
    CHECK(origin.at("ENCODER") == mwm::ValueOrigin::File);
    CHECK(origin.at("LOG_LEVEL") == mwm::ValueOrigin::Default);
    CHECK(layered.channels.size() == 2);
}

TEST_CASE("invalid configuration")
{
    CHECK_THROWS_AS(mwm::parseConfig({{"MONITOR_CHANNELS", "0"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"ENCODER", "vp9"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"NO_SUCH", "1"}}), mwm::ConfigError);
    CHECK_THROWS_AS(mwm::parseConfig({{"CH1_DOWNMIX", "surround"}}), mwm::ConfigError);
}

TEST_CASE("channel settings override globals")
{
    auto cfg = mwm::parseConfig({{"MONITOR_PREVIEW_HEIGHT", "360"}, {"CH2_PREVIEW_HEIGHT", "720"}, {"CH2_AUDIO_PAIR", "3"}, {"CH2_DOWNMIX", "mono"}});
    CHECK(cfg.channels[0].preview_height == 360);
    CHECK(cfg.channels[1].preview_height == 720);
    CHECK(cfg.channels[1].audio_pair == 3);
    CHECK(cfg.channels[1].downmix == "mono");
}

TEST_CASE("config file channels array")
{
    auto const path = std::string("/tmp/mwm-config-test.json");
    {
        std::ofstream out(path);
        out << R"({"MONITOR_CHANNELS":2,"channels":[{"index":1,"video_label":"PGM","audio_pair":2}]})";
    }
    std::vector<mwm::ChannelSettings> channels;
    auto const values = mwm::loadConfigFile(path, &channels);
    auto cfg = mwm::parseConfig(values);
    CHECK(cfg.monitor_channels == 2);
    CHECK(cfg.channels[0].video_label == "PGM");
    CHECK(cfg.channels[0].audio_pair == 2);
    CHECK(cfg.channels[0].preview_height == 540);
    // At start (and for PUT /api/v1/config) the file is read without the channel list: the keys stay.
    auto const flat = mwm::loadConfigFile(path, nullptr);
    CHECK(flat.at("CH1_VIDEO_LABEL") == "PGM");
    CHECK(flat.at("CH1_AUDIO_PAIR") == "2");
}

TEST_CASE("an empty value is not set")
{
    std::map<std::string, mwm::ValueOrigin> origin;
    auto const cfg = mwm::loadLayered({{"WEB_PORT", "9000"}, {"NMOS_LABEL", "File"}, {"LOG_LEVEL", ""}},
        {{"WEB_PORT", ""}, {"NMOS_LABEL", ""}, {"NMOS_ENABLE", ""}, {"MONITOR_CHANNELS", ""}, {"STATE_DIR", ""}, {"CH1_OVERLAY", ""}, {"MEDIAMTX_RTSP_URL", ""}}, {},
        &origin);
    CHECK(cfg.web_port == 9000);
    CHECK(cfg.nmos_label == "File");
    CHECK(cfg.log_level == "info");
    CHECK(cfg.nmos_enable);
    CHECK(cfg.monitor_channels == 4);
    CHECK(cfg.state_dir == "/config");
    CHECK(cfg.channels[0].overlay);
    CHECK(origin.at("WEB_PORT") == mwm::ValueOrigin::File);
    CHECK(origin.at("NMOS_ENABLE") == mwm::ValueOrigin::Default);
}

TEST_CASE("yes/no settings and the log level take their words only, and say which setting is wrong")
{
    auto const error = [](std::map<std::string, std::string> const& values) -> std::string {
        try
        {
            mwm::loadLayered({}, values, {});
        }
        catch (mwm::ConfigError const& ex)
        {
            return ex.what();
        }
        return "";
    };
    for (std::string const key : {"NMOS_ENABLE", "NMOS_DNS_SD", "MXL_CLEANUP_ON_EXIT", "METRICS_AUDIO_PEAK", "TSL_ENABLE", "CH1_OVERLAY", "CH1_TALLY_TEXT"})
    {
        for (std::string const value : {"true", "FALSE", "1", "0", "Yes", "no", "ON", "off"})
        {
            CHECK(error({{key, value}}).empty());
        }
        for (std::string const value : {"ture", "2", "enabled", "0.5", " true"})
        {
            CHECK(error({{key, value}}).find(key) != std::string::npos);
        }
    }
    CHECK(error({{"LOG_LEVEL", "verbose"}}).find("LOG_LEVEL") != std::string::npos);
    CHECK(error({{"LOG_LEVEL", "DEBUG"}}).empty());
}

TEST_CASE("numbers with a fraction in the configuration file are refused, not cut")
{
    for (auto const* text : {R"({"MONITOR_CHANNELS":2.5})", R"({"NMOS_ENABLE":0.5})", R"({"channels":[{"index":1,"max_fps":12.5}]})"})
    {
        CHECK_THROWS_AS(mwm::parseConfig(mwm::parseConfigFile(text, nullptr)), mwm::ConfigError);
    }
    auto const cfg = mwm::parseConfig(mwm::parseConfigFile(R"({"MONITOR_CHANNELS":2,"NMOS_ENABLE":0,"WEB_PORT":18100})", nullptr));
    CHECK(cfg.monitor_channels == 2);
    CHECK_FALSE(cfg.nmos_enable);
    CHECK(cfg.web_port == 18100);
}

TEST_CASE("labels that several channels have")
{
    CHECK(mwm::duplicateLabels(mwm::parseConfig({})).empty());
    // The video and the audio label of one channel may be the same.
    auto const labels = mwm::duplicateLabels(
        mwm::parseConfig({{"CH1_VIDEO_LABEL", "PGM"}, {"CH1_AUDIO_LABEL", "PGM"}, {"CH3_VIDEO_LABEL", "PGM"}, {"CH2_AUDIO_LABEL", "Desk"}, {"CH4_AUDIO_LABEL", "Desk"}}));
    CHECK(labels == std::map<std::string, std::set<int>>{{"PGM", {1, 3}}, {"Desk", {2, 4}}});
}
