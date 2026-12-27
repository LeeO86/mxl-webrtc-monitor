#pragma once

#include <cmath>
#include <ctime>

namespace mwm
{
constexpr long kTaiUtcOffsetS = 37; // since 2017

// CLOCK_TAI minus CLOCK_REALTIME in whole seconds: the TAI offset the kernel was given (0 when nobody set it).
inline long taiOffsetSeconds()
{
    timespec tai{};
    timespec utc{};
    ::clock_gettime(CLOCK_TAI, &tai);
    ::clock_gettime(CLOCK_REALTIME, &utc);
    return std::lround(static_cast<double>(tai.tv_sec - utc.tv_sec) + static_cast<double>(tai.tv_nsec - utc.tv_nsec) / 1e9);
}
} // namespace mwm
