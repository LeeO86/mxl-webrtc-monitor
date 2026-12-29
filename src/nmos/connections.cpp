#include "nmos/connections.hpp"

#include "util/atomicfile.hpp"
#include "util/jsonutil.hpp"
#include "util/logging.hpp"
#include "util/uuid.hpp"

#include <filesystem>
#include <fstream>
#include <mutex>
#include <set>
#include <sstream>

namespace mwm
{
namespace
{
std::filesystem::path connectionsPath(Config const& cfg)
{
    return std::filesystem::path(cfg.state_dir) / "is05.json";
}

std::string fieldOrEmpty(picojson::value const& object, std::string const& key)
{
    if (!object.is<picojson::object>())
    {
        return {};
    }
    auto const& obj = object.get<picojson::object>();
    auto const it = obj.find(key);
    if (it == obj.end() || it->second.is<picojson::null>() || !it->second.is<std::string>())
    {
        return {};
    }
    return it->second.get<std::string>();
}

picojson::value legJson(LegRoute const& route)
{
    picojson::object out;
    out["master_enable"] = picojson::value(route.master_enable);
    out["mxl_domain_id"] = route.domain_id.empty() ? picojson::value() : picojson::value(route.domain_id);
    out["mxl_flow_id"] = route.flow_id.empty() ? picojson::value() : picojson::value(route.flow_id);
    out["sender_id"] = route.sender_id.empty() ? picojson::value() : picojson::value(route.sender_id);
    return picojson::value(out);
}

void applyLeg(ChannelBook& book, int index, LegKind kind, picojson::value const& value)
{
    if (!value.is<picojson::object>())
    {
        return;
    }
    auto const& obj = value.get<picojson::object>();
    auto const enableIt = obj.find("master_enable");
    bool enable = false;
    if (enableIt != obj.end() && enableIt->second.is<bool>())
    {
        enable = enableIt->second.get<bool>();
    }
    book.setRoute(index, kind, enable, fieldOrEmpty(value, "mxl_domain_id"), fieldOrEmpty(value, "mxl_flow_id"), fieldOrEmpty(value, "sender_id"));
}

// The next connection writes is05.json anew: what could not be read stays beside it.
void ignoreFile(std::filesystem::path const& path, std::string const& error)
{
    auto const kept = path.string() + ".invalid";
    std::error_code ec;
    std::filesystem::rename(path, kept, ec);
    log::warn("is05_state_ignored", {{"path", path.string()}, {"error", error}, {"kept_as", ec ? "" : kept}});
}

LegRoute readRoute(picojson::value const& leg, std::string const& where)
{
    if (!leg.is<picojson::object>() || !leg.contains("master_enable") || !leg.get("master_enable").is<bool>())
    {
        throw ConfigError(where + " needs master_enable (true or false)");
    }
    LegRoute route;
    route.master_enable = leg.get("master_enable").get<bool>();
    for (auto const& [key, out] : {std::pair{"mxl_domain_id", &route.domain_id}, {"mxl_flow_id", &route.flow_id}, {"sender_id", &route.sender_id}})
    {
        if (!leg.contains(key) || leg.get(key).is<picojson::null>())
        {
            continue;
        }
        auto const id = leg.get(key).is<std::string>() ? parseUuid(leg.get(key).get<std::string>()) : std::nullopt;
        if (!id)
        {
            throw ConfigError(where + ": " + key + " must be a UUID or null");
        }
        *out = *id;
    }
    return route;
}
} // namespace

void loadConnections(Config const& cfg, ChannelBook& book)
{
    auto const path = connectionsPath(cfg);
    std::ifstream in(path);
    if (!in)
    {
        return;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    std::string err;
    auto const root = json::parse(buffer.str(), &err);
    if (!err.empty() || !root.is<picojson::object>())
    {
        ignoreFile(path, err.empty() ? "not a JSON object" : err);
        return;
    }
    auto const& obj = root.get<picojson::object>();
    auto const channels = obj.find("channels");
    if (channels == obj.end() || !channels->second.is<picojson::array>())
    {
        ignoreFile(path, "channels array missing");
        return;
    }
    for (auto const& item : channels->second.get<picojson::array>())
    {
        if (!item.is<picojson::object>())
        {
            continue;
        }
        auto const& channel = item.get<picojson::object>();
        auto const indexIt = channel.find("index");
        if (indexIt == channel.end() || !indexIt->second.is<double>())
        {
            continue;
        }
        int const index = static_cast<int>(indexIt->second.get<double>());
        if (index < 1 || index > cfg.monitor_channels)
        {
            continue;
        }
        auto const video = channel.find("video");
        auto const audio = channel.find("audio");
        if (video != channel.end())
        {
            applyLeg(book, index, LegKind::Video, video->second);
        }
        if (audio != channel.end())
        {
            applyLeg(book, index, LegKind::Audio, audio->second);
        }
    }
    log::info("is05_state_loaded", {{"path", path.string()}});
}

picojson::value connectionsJson(ChannelBook const& book)
{
    picojson::object root;
    root["version"] = picojson::value(1.0);
    picojson::array channels;
    for (auto const& view : book.snapshot())
    {
        picojson::object item;
        item["index"] = picojson::value(static_cast<double>(view.settings.index));
        item["video"] = legJson(view.video);
        item["audio"] = legJson(view.audio);
        channels.push_back(picojson::value(item));
    }
    root["channels"] = picojson::value(channels);
    return picojson::value(root);
}

void saveConnections(Config const& cfg, ChannelBook const& book)
{
    static std::mutex mu; // an activation and an import may save at the same time
    std::lock_guard const lock{mu};
    std::error_code ec;
    std::filesystem::create_directories(cfg.state_dir, ec);
    auto const path = connectionsPath(cfg);
    if (!writeFileAtomic(path.string(), connectionsJson(book).serialize()))
    {
        throw ConfigError("cannot write " + path.string());
    }
}

std::vector<ChannelRoute> readConnections(std::string const& document)
{
    std::string err;
    auto const root = json::parse(document, &err);
    if (!err.empty() || !root.is<picojson::object>() || !root.contains("connections") || !root.get("connections").is<picojson::object>() ||
        !root.get("connections").contains("channels") || !root.get("connections").get("channels").is<picojson::array>())
    {
        throw ConfigError("the document has no connections with a list of channels");
    }
    std::vector<ChannelRoute> routes;
    std::set<int> seen;
    for (auto const& item : root.get("connections").get("channels").get<picojson::array>())
    {
        double const number = item.is<picojson::object>() && item.contains("index") && item.get("index").is<double>() ? item.get("index").get<double>() : 0;
        int const index = number >= 1 && number <= 1000 ? static_cast<int>(number) : 0;
        if (index == 0 || index != number || !seen.insert(index).second)
        {
            throw ConfigError("connections: each channel needs its own index (1, 2, ...)");
        }
        for (auto const& [key, kind] : {std::pair{"video", LegKind::Video}, {"audio", LegKind::Audio}})
        {
            if (item.contains(key))
            {
                routes.push_back({index, kind, readRoute(item.get(key), "connections of channel " + std::to_string(index) + ", " + key)});
            }
        }
    }
    return routes;
}

std::vector<ChannelRoute> routeChanges(ChannelBook const& book, std::vector<ChannelRoute> const& wanted)
{
    std::vector<ChannelRoute> changes;
    for (auto const& view : book.snapshot())
    {
        for (auto const kind : {LegKind::Video, LegKind::Audio})
        {
            auto const& now = kind == LegKind::Video ? view.video : view.audio;
            auto next = now;
            next.master_enable = false;
            for (auto const& item : wanted)
            {
                if (item.channel == view.settings.index && item.kind == kind)
                {
                    next = item.route;
                }
            }
            if (next.master_enable != now.master_enable || next.domain_id != now.domain_id || next.flow_id != now.flow_id || next.sender_id != now.sender_id)
            {
                changes.push_back({view.settings.index, kind, next});
            }
        }
    }
    return changes;
}
} // namespace mwm
