#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>

namespace mwm
{
// Written by a media thread after every turn of its loop and read by /livez. Nothing counts before the
// end of the first turn: the start (the first pipeline, the encoder) can take its time.
class Heartbeat
{
public:
    static constexpr std::int64_t kLimitMs = 10000;

    void beat() { last_.store(now()); }
    // This time does not count, e.g. while a pipeline waits for its server.
    void skip(std::int64_t ms)
    {
        if (last_.load() != 0)
        {
            last_.fetch_add(ms);
        }
    }
    // The loop runs and has not moved for longer than the limit.
    bool stalled(std::int64_t limitMs = kLimitMs) const
    {
        auto const last = last_.load();
        return last != 0 && now() - last > limitMs;
    }

private:
    // Never 0, which means "no turn yet".
    static std::int64_t now()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() + 1;
    }
    std::atomic<std::int64_t> last_{0};
};
} // namespace mwm
