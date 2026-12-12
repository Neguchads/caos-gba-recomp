#include "graphics/gpu_sync_policy.hpp"

#include <cassert>
#include <limits>

using namespace aria::graphics;

int main() {
    // 60 Hz uses 20 ms to enter immediate mode and 18 ms to return to VSync.
    assert(!ShouldUseImmediateForAdaptive(20.0, 60.0, false));
    assert(ShouldUseImmediateForAdaptive(20.1, 60.0, false));
    assert(ShouldUseImmediateForAdaptive(18.1, 60.0, true));
    assert(!ShouldUseImmediateForAdaptive(18.0, 60.0, true));

    // The policy scales its hysteresis to the active display refresh interval.
    assert(!ShouldUseImmediateForAdaptive(10.0, 120.0, false));
    assert(ShouldUseImmediateForAdaptive(10.1, 120.0, false));
    assert(ShouldUseImmediateForAdaptive(9.1, 120.0, true));
    assert(!ShouldUseImmediateForAdaptive(9.0, 120.0, true));
    assert(ShouldUseImmediateForAdaptive(8.4, 144.0, false));

    // Missing or invalid display rates use the documented 60 Hz fallback.
    const double invalid = std::numeric_limits<double>::quiet_NaN();
    assert(GpuRefreshRateOrDefault(0.0) == kGpuAdaptiveDefaultRefreshHz);
    assert(GpuRefreshRateOrDefault(invalid) == kGpuAdaptiveDefaultRefreshHz);
    assert(GpuRefreshRateOrDefault(60.0) == 60.0);
    assert(ShouldUseImmediateForAdaptive(20.1, invalid, false));
    return 0;
}
