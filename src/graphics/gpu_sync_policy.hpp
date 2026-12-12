#pragma once

#include <cmath>

namespace aria::graphics {

inline constexpr double kGpuAdaptiveDefaultRefreshHz = 60.0;
inline constexpr double kGpuAdaptiveEnterImmediateMultiplier = 1.20;
inline constexpr double kGpuAdaptiveLeaveImmediateMultiplier = 1.08;

inline double GpuRefreshRateOrDefault(double refreshRateHz) {
    return std::isfinite(refreshRateHz) && refreshRateHz >= 1.0 && refreshRateHz <= 1000.0
        ? refreshRateHz : kGpuAdaptiveDefaultRefreshHz;
}

inline bool ShouldUseImmediateForAdaptive(double averageFrameMs, double refreshRateHz,
                                          bool currentlyImmediate) {
    const double refreshIntervalMs = 1000.0 / GpuRefreshRateOrDefault(refreshRateHz);
    const double multiplier = currentlyImmediate
        ? kGpuAdaptiveLeaveImmediateMultiplier : kGpuAdaptiveEnterImmediateMultiplier;
    return averageFrameMs > refreshIntervalMs * multiplier;
}

} // namespace aria::graphics
