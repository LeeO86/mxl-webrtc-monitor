#include "doctest/doctest.h"

#include "domain/scan.hpp"

#include <filesystem>
#include <fstream>

TEST_CASE("domain scan uses id and accepts mirror domains")
{
    auto const root = std::filesystem::temp_directory_path() / "mwm-domain-scan";
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root / "mirror-abc");
    std::filesystem::create_directories(root / "plain");
    std::filesystem::create_directories(root / "nested" / "child");
    std::filesystem::create_directories(root / "noid");
    {
        std::ofstream out(root / "mirror-abc" / "domain_def.json");
        out << R"({"id":"aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa","x-mxl-fabrics-agent":{"mode":"mirror"},"ignored":true})";
    }
    {
        std::ofstream out(root / "plain" / "domain_def.json");
        out << R"({"id":"bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb","label":"plain"})";
    }
    {
        std::ofstream out(root / "nested" / "child" / "domain_def.json");
        out << R"({"id":"cccccccc-cccc-4ccc-8ccc-cccccccccccc"})";
    }
    {
        std::ofstream out(root / "noid" / "domain_def.json");
        out << R"({"label":"missing id"})";
    }
    auto const found = mwm::scanDomains(root.string());
    CHECK(found.size() == 2);
    auto const mirror = mwm::resolveDomain(root.string(), "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa");
    REQUIRE(mirror.has_value());
    CHECK(mirror->mirror);
    CHECK(mirror->path.find("mirror-abc") != std::string::npos);
    auto const plain = mwm::resolveDomain(root.string(), "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb");
    REQUIRE(plain.has_value());
    CHECK_FALSE(plain->mirror);
    CHECK_FALSE(mwm::resolveDomain(root.string(), "cccccccc-cccc-4ccc-8ccc-cccccccccccc").has_value());
    std::filesystem::remove_all(root);
}

TEST_CASE("a domain id in capital letters is the same id")
{
    auto const root = std::filesystem::temp_directory_path() / "mwm-domain-capitals";
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root / "one");
    std::ofstream(root / "one" / "domain_def.json") << R"({"id":"AAAAAAAA-AAAA-4AAA-8AAA-AAAAAAAAAAAA"})";
    CHECK(mwm::resolveDomain(root.string(), "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa", "").has_value());
    std::filesystem::remove_all(root);
}

TEST_CASE("a mirror with the id of its origin: the domain that has the flow wins")
{
    auto const root = std::filesystem::temp_directory_path() / "mwm-domain-same-id";
    std::filesystem::remove_all(root);
    std::string const id = "aaaaaaaa-aaaa-4aaa-8aaa-aaaaaaaaaaaa";
    std::string const flow = "bbbbbbbb-bbbb-4bbb-8bbb-bbbbbbbbbbbb";
    for (auto const* name : {"a-mirror", "b-origin", "c-mirror"})
    {
        std::filesystem::create_directories(root / name);
        std::ofstream(root / name / "domain_def.json") << "{\"id\":\"" << id << "\"" << (name[0] == 'b' ? "" : ",\"x-mxl-fabrics-agent\":{\"mirror\":true}") << "}";
    }
    // No domain has the flow yet: the original.
    CHECK(mwm::resolveDomain(root.string(), id, flow)->path == (root / "b-origin").string());
    std::filesystem::create_directories(root / "c-mirror" / (flow + ".mxl-flow"));
    CHECK(mwm::resolveDomain(root.string(), id, flow)->path == (root / "c-mirror").string());
    std::filesystem::create_directories(root / "b-origin" / (flow + ".mxl-flow"));
    CHECK(mwm::resolveDomain(root.string(), id, flow)->path == (root / "b-origin").string());
    // Both have it: the one that the reader found alive.
    CHECK(mwm::resolveDomain(root.string(), id, flow, mwm::flowDir((root / "c-mirror").string(), flow))->path == (root / "c-mirror").string());
    std::filesystem::remove_all(root);
}
