#include "util/atomicfile.hpp"

#include "util/logging.hpp"

#include <fcntl.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <cstring>

namespace mwm
{
bool writeFileAtomic(std::string const& path, std::string_view content)
{
    auto const tmp = path + ".tmp";
    int const fd = ::open(tmp.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
    bool ok = fd >= 0;
    while (ok && !content.empty())
    {
        auto const n = ::write(fd, content.data(), content.size());
        if (n < 0 && errno == EINTR)
        {
            continue;
        }
        ok = n > 0;
        content.remove_prefix(ok ? static_cast<std::size_t>(n) : 0);
    }
    ok = ok && ::fsync(fd) == 0;
    int error = errno;
    if (fd >= 0)
    {
        ::close(fd);
    }
    if (ok && std::rename(tmp.c_str(), path.c_str()) != 0)
    {
        ok = false;
        error = errno;
    }
    if (!ok)
    {
        ::unlink(tmp.c_str());
        log::error("state_write_failed", {{"path", path}, {"error", std::strerror(error)}});
    }
    return ok;
}
} // namespace mwm
