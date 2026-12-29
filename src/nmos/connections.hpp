#pragma once

#include "channel/book.hpp"
#include "config/config.hpp"
#include "util/jsonutil.hpp"

#include <vector>

namespace mwm
{
// Active IS-05 routes live in STATE_DIR/is05.json. A missing or unreadable file
// is ignored. A corrupt file is logged and kept as is05.json.invalid.
void loadConnections(Config const& cfg, ChannelBook& book);
void saveConnections(Config const& cfg, ChannelBook const& book);

// The routes in the layout of is05.json, for "connections" of the exported document.
picojson::value connectionsJson(ChannelBook const& book);

struct ChannelRoute
{
    int channel = 0;
    LegKind kind = LegKind::Video;
    LegRoute route;
};
// The "connections" of an exported document. Throws ConfigError when they are missing or wrong.
std::vector<ChannelRoute> readConnections(std::string const& document);
// What has to change in `book` for it to have the `wanted` routes: a receiver that is not in them is
// disconnected, one that has its route already is left out.
std::vector<ChannelRoute> routeChanges(ChannelBook const& book, std::vector<ChannelRoute> const& wanted);
} // namespace mwm
