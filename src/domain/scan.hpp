#pragma once

#include <optional>
#include <string>
#include <vector>

namespace mwm
{
struct DomainInfo
{
    std::string path;
    std::string id;
    bool mirror = false;
};

// Direct children of root that contain domain_def.json. Identity is the id
// field. Mirror domains (x-mxl-fabrics-agent) are included like any other domain.
std::vector<DomainInfo> scanDomains(std::string const& root);
// The domain with this id. A mirror can carry the id of its origin, so there may be several: the one that
// has the flow `flowId` on disk wins, then `liveFlow` (the flow directory the reader found alive), then an
// original before a mirror.
std::optional<DomainInfo> resolveDomain(std::string const& root, std::string const& id, std::string const& flowId = {}, std::string const& liveFlow = {});
// <domain>/<flow id>.mxl-flow
std::string flowDir(std::string const& domainDir, std::string const& flowId);
} // namespace mwm
