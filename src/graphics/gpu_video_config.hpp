#pragma once

#include <cstddef>

namespace aria::graphics {

// Numeric values are persisted in [GpuVideo].
enum class GpuBackend { Auto = 0, Direct3D12 = 1, Vulkan = 2, Legacy = 3 };
enum class GpuSync { Immediate = 0, Vsync = 1, Mailbox = 2, Adaptive = 3 };
enum class GpuAspect { Authentic = 0, Wide = 1, Stretch = 2, Integer = 3 };
enum class GpuScaleFilter {
    Nearest = 0, Linear = 1, Pixellate = 2, PixelAA = 3, Bandlimited = 4,
    Mmpx = 5, OmniScale = 6, ScaleFxHybrid = 7,
};
enum class GpuDisplayEffect { None = 0, Scanlines = 1, Crt = 2, Lcd = 3 };

inline constexpr int kGpuMinScale = 2;
inline constexpr int kGpuMaxScale = 6;
inline constexpr int kGpuMinSafeArea = 0;
inline constexpr int kGpuMaxSafeArea = 10;

struct GpuVideoConfig {
    GpuBackend backend = GpuBackend::Auto;
    GpuSync sync = GpuSync::Vsync;
    GpuAspect aspect = GpuAspect::Authentic;
    GpuScaleFilter filter = GpuScaleFilter::Nearest;
    GpuDisplayEffect displayEffect = GpuDisplayEffect::None;
    int scale = 4;
    int safeArea = 0; // Percentage inset on each edge.
    float brightness = 1.0f;
    float contrast = 1.0f;
    float saturation = 1.0f;
    float gamma = 1.0f;
    float temperature = 0.0f;
    float vignette = 0.0f;
    float sharpness = 0.0f;
    float gdapt = 0.0f;
    float bloom = 0.0f;

    constexpr bool operator==(const GpuVideoConfig&) const = default;
};

enum class GpuPreset { Authentic, Handheld, Crt, Crisp, Vibrant, Cinema };
inline constexpr std::size_t kGpuPresetCount = static_cast<std::size_t>(GpuPreset::Cinema) + 1;

constexpr GpuVideoConfig GpuVideoPreset(GpuPreset preset) {
    GpuVideoConfig video;
    switch (preset) {
        case GpuPreset::Authentic:
            break;
        case GpuPreset::Handheld:
            video.displayEffect = GpuDisplayEffect::Lcd;
            video.contrast = 0.94f;
            video.saturation = 0.80f;
            video.temperature = 0.18f;
            break;
        case GpuPreset::Crt:
            video.filter = GpuScaleFilter::Bandlimited;
            video.displayEffect = GpuDisplayEffect::Crt;
            video.gamma = 1.1f;
            video.vignette = 0.18f;
            video.bloom = 0.12f;
            break;
        case GpuPreset::Crisp:
            video.filter = GpuScaleFilter::PixelAA;
            video.sharpness = 0.35f;
            break;
        case GpuPreset::Vibrant:
            video.filter = GpuScaleFilter::OmniScale;
            video.contrast = 1.08f;
            video.saturation = 1.25f;
            video.gdapt = 0.35f;
            video.bloom = 0.10f;
            break;
        case GpuPreset::Cinema:
            video.filter = GpuScaleFilter::Linear;
            video.contrast = 1.12f;
            video.saturation = 0.90f;
            video.temperature = 0.12f;
            video.vignette = 0.25f;
            video.bloom = 0.15f;
            break;
    }
    return video;
}

} // namespace aria::graphics
