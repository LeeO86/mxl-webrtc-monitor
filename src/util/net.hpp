#pragma once

#include <optional>
#include <string>
#include <utility>

namespace mwm
{
std::string hostname();
std::string firstNonLoopbackIpv4();
// False when another process listens on the TCP port.
bool portFree(int port);
std::optional<std::pair<std::string, int>> splitHostPort(std::string text);
} // namespace mwm
