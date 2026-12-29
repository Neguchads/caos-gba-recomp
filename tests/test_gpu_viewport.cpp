#include "graphics/gpu_viewport.hpp"

#include <cassert>

using namespace aria::graphics;

int main() {
    GpuVideoConfig video;

    const auto authentic = FitGpuViewport(1920, 1080, 240, 160, video);
    assert(authentic.x == 150 && authentic.y == 0);
    assert(authentic.width == 1620 && authentic.height == 1080);

    // Wide mode reserves a 16:9 target area and preserves the source ratio.
    // With the validated 284x160 widescreen source, it fills that area.
    video.aspect = GpuAspect::Wide;
    const auto wide = FitGpuViewport(1920, 1080, 284, 160, video);
    assert(wide.x == 1 && wide.y == 0);
    assert(wide.width == 1917 && wide.height == 1080);

    // If game-side adaptive widescreen is disabled, keep the 240x160 image
    // undistorted inside the same wide target.
    const auto wideNative = FitGpuViewport(1920, 1080, 240, 160, video);
    assert(wideNative.x == 150 && wideNative.y == 0);
    assert(wideNative.width == 1620 && wideNative.height == 1080);

    // The UI labels this as an upscale factor used by Integer mode; the other
    // aspect modes fit the source to the available area independent of it.
    video.aspect = GpuAspect::Authentic;
    video.scale = 2;
    const auto authenticScale2 = FitGpuViewport(1920, 1080, 240, 160, video);
    video.scale = 6;
    const auto authenticScale6 = FitGpuViewport(1920, 1080, 240, 160, video);
    assert(authenticScale2.x == authenticScale6.x && authenticScale2.y == authenticScale6.y);
    assert(authenticScale2.width == authenticScale6.width &&
           authenticScale2.height == authenticScale6.height);

    video.aspect = GpuAspect::Integer;
    video.scale = 2;
    const auto integer2x = FitGpuViewport(1920, 1080, 240, 160, video);
    assert(integer2x.x == 720 && integer2x.y == 380);
    assert(integer2x.width == 480 && integer2x.height == 320);

    video.scale = 6;
    const auto integer = FitGpuViewport(1920, 1080, 240, 160, video);
    assert(integer.x == 240 && integer.y == 60);
    assert(integer.width == 1440 && integer.height == 960);

    video.aspect = GpuAspect::Authentic;
    video.safeArea = 10;
    const auto safe = FitGpuViewport(1920, 1080, 240, 160, video);
    assert(safe.x == 312 && safe.y == 108);
    assert(safe.width == 1296 && safe.height == 864);

    video.aspect = GpuAspect::Stretch;
    const auto stretched = FitGpuViewport(1920, 1080, 240, 160, video);
    assert(stretched.x == 192 && stretched.y == 108);
    assert(stretched.width == 1536 && stretched.height == 864);

    assert(FitGpuViewport(0, 1080, 240, 160, video).width == 0);
    assert(FitGpuViewport(1920, 1080, 0, 160, video).height == 0);
    return 0;
}
