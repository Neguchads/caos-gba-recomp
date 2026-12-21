#pragma once

#include "graphics/gpu_video_config.hpp"

#include <algorithm>

namespace aria::graphics {

struct GpuViewport { int x, y, width, height; };

inline GpuViewport FitGpuViewport(int width, int height, int sourceWidth, int sourceHeight,
                                  const GpuVideoConfig& video) {
    if (width <= 0 || height <= 0 || sourceWidth <= 0 || sourceHeight <= 0) return {};
    int availableWidth = std::max(1, width - 2 * (width * video.safeArea / 100));
    int availableHeight = std::max(1, height - 2 * (height * video.safeArea / 100));

    if (video.aspect == GpuAspect::Wide) {
        availableWidth = std::min(availableWidth, availableHeight * 16 / 9);
        availableHeight = std::min(availableHeight, availableWidth * 9 / 16);
    }

    int outputWidth = availableWidth;
    int outputHeight = availableHeight;
    if (video.aspect != GpuAspect::Stretch) {
        const auto integer = std::min({availableWidth / sourceWidth,
                                       availableHeight / sourceHeight, video.scale});
        if (video.aspect == GpuAspect::Integer && integer >= 1) {
            outputWidth = sourceWidth * integer;
            outputHeight = sourceHeight * integer;
        } else {
            const auto fit = std::min(double(availableWidth) / sourceWidth,
                                      double(availableHeight) / sourceHeight);
            outputWidth = std::max(1, int(sourceWidth * fit));
            outputHeight = std::max(1, int(sourceHeight * fit));
        }
    }
    return {(width - outputWidth) / 2, (height - outputHeight) / 2, outputWidth, outputHeight};
}

} // namespace aria::graphics
