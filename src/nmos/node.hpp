#pragma once

#include "channel/book.hpp"
#include "config/config.hpp"
#include "nmos/connections.hpp"

#include <memory>
#include <string>

namespace mwm
{
// The node in the registry, as the Query API shows it.
enum class Registration
{
    NotUsed, // no registry configured
    Never,   // not registered since the start
    Registered,
    Lost, // was registered, is not now
};

class NmosNode
{
public:
    NmosNode(Config cfg, ChannelBook& book);
    ~NmosNode();

    NmosNode(NmosNode const&) = delete;
    NmosNode& operator=(NmosNode const&) = delete;

    void start();
    void stop();
    bool running() const;
    bool registered() const;
    std::string nodeId() const;
    std::string summary() const;
    // Sets these routes as an NMOS controller does, so IS-05, IS-04 and is05.json have them too. A
    // channel without receivers (NMOS off, or added since the start) gets its route directly.
    // Returns the receivers that did not take it, e.g. "channel 2 video"; empty when all did.
    std::string connect(std::vector<ChannelRoute> const& routes);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace mwm
