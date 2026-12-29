#include "domain/scan.hpp"

#include "util/jsonutil.hpp"
#include "util/uuid.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace mwm
{
std::vector<DomainInfo> scanDomains(std::string const& root)
{
    std::vector<DomainInfo> found;
    std::error_code ec;
    if (!std::filesystem::is_directory(root, ec))
    {
        return found;
    }
    // Without exceptions: the root can go away while it is read.
    for (auto it = std::filesystem::directory_iterator(root, ec); !ec && it != std::filesystem::directory_iterator(); it.increment(ec))
    {
        auto const& entry = *it;
        std::error_code entryEc;
        if (!entry.is_directory(entryEc))
        {
            continue;
        }
        auto const def = entry.path() / "domain_def.json";
        if (!std::filesystem::is_regular_file(def, entryEc))
        {
            continue;
        }
        std::ifstream in(def);
        if (!in)
        {
            continue;
        }
        std::stringstream buffer;
        buffer << in.rdbuf();
        std::string err;
        auto const rootJson = json::parse(buffer.str(), &err);
        if (!err.empty() || !rootJson.is<picojson::object>())
        {
            continue;
        }
        auto const id = json::fieldString(rootJson, "id");
        if (id.empty())
        {
            continue;
        }
        DomainInfo info;
        info.path = entry.path().string();
        info.id = parseUuid(id).value_or(id); // in small letters, as NMOS writes it
        auto const& obj = rootJson.get<picojson::object>();
        auto const mirror = obj.find("x-mxl-fabrics-agent");
        info.mirror = mirror != obj.end() && mirror->second.is<picojson::object>();
        found.push_back(std::move(info));
    }
    return found;
}

std::string flowDir(std::string const& domainDir, std::string const& flowId)
{
    return (std::filesystem::path(domainDir) / (flowId + ".mxl-flow")).string();
}

std::optional<DomainInfo> resolveDomain(std::string const& root, std::string const& id, std::string const& flowId, std::string const& liveFlow)
{
    std::optional<DomainInfo> best;
    int bestRank = -1;
    for (auto const& domain : scanDomains(root))
    {
        if (domain.id != id)
        {
            continue;
        }
        std::error_code ec;
        auto const flow = flowDir(domain.path, flowId);
        bool const hasFlow = !flowId.empty() && std::filesystem::exists(flow, ec);
        int const rank = (hasFlow ? 4 : 0) + (flow == liveFlow ? 2 : 0) + (domain.mirror ? 0 : 1);
        if (rank > bestRank)
        {
            best = domain;
            bestRank = rank;
        }
    }
    return best;
}
} // namespace mwm
