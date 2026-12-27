#pragma once

#include <string>
#include <string_view>

namespace mwm
{
// Replaces `path` with `content`: a temporary file next to it, written and synced, then renamed, so a
// copy or a restart at any time sees the old or the new content. On failure (a full volume) `path` keeps
// its old content, `state_write_failed` is logged and false is returned.
bool writeFileAtomic(std::string const& path, std::string_view content);
} // namespace mwm
