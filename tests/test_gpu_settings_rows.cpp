#include "ui/settings_rows.hpp"

#include "config/config_system.hpp"
#include "graphics/gpu_video_config.hpp"
#include "recomp_runtime_ui.h"

#include <array>
#include <cassert>
#include <chrono>
#include <filesystem>
#include <string_view>

using aria::config::ConfigSystem;
using aria::graphics::GpuBackend;
using aria::graphics::GpuPreset;
using aria::graphics::GpuSync;
using aria::graphics::GpuVideoConfig;
using aria::graphics::GpuVideoPreset;

namespace {

struct PresetAction {
    const char* key;
    GpuPreset preset;
};

constexpr std::array kPresetActions{
    PresetAction{"video.preset.authentic", GpuPreset::Authentic},
    PresetAction{"video.preset.handheld", GpuPreset::Handheld},
    PresetAction{"video.preset.crt", GpuPreset::Crt},
    PresetAction{"video.preset.crisp", GpuPreset::Crisp},
    PresetAction{"video.preset.vibrant", GpuPreset::Vibrant},
    PresetAction{"video.preset.cinema", GpuPreset::Cinema},
};

const RecompRuntimeUiItem* FindItem(const RecompRuntimeUiItem* items, std::size_t count,
                                    std::string_view key) {
    for (std::size_t i = 0; i < count; ++i) {
        if (items[i].key && key == items[i].key) return &items[i];
    }
    return nullptr;
}

} // namespace

int main() {
    auto& config = ConfigSystem::Get();
    config.ResetToDefaults();

    const auto unique = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto configPath = std::filesystem::temp_directory_path() /
        ("aria-gpu-settings-" + std::to_string(unique) + ".ini");
    aria::ui::SetConfigSavePath(configPath.string());

    const auto* items = static_cast<const RecompRuntimeUiItem*>(aria::ui::AriaSettingsItems());
    const auto itemCount = aria::ui::AriaSettingsItemCount();
    assert(items != nullptr);
    for (const auto& action : kPresetActions) {
        const auto* item = FindItem(items, itemCount, action.key);
        assert(item != nullptr);
        assert(item->type == RECOMP_RUNTIME_UI_ACTION);
    }

    const auto* scale = FindItem(items, itemCount, "video.scale");
    assert(scale != nullptr && scale->minimum == 2 && scale->maximum == 6);

    config.GetConfig().gpuVideo.backend = GpuBackend::Vulkan;
    config.GetConfig().gpuVideo.sync = GpuSync::Mailbox;

    int value = -1;
    assert(aria::ui::AriaUiGet("video.scale", &value) == 1 && value == 4);
    assert(aria::ui::AriaUiSet("video.scale", 2) == 1);
    assert(config.GetConfig().gpuVideo.scale == 2);
    assert(aria::ui::AriaUiSet("video.safe_area", 10) == 1);
    const auto beforeInvalid = config.GetConfig().gpuVideo;
    assert(aria::ui::AriaUiSet("video.safe_area", 11) == 0);
    assert(config.GetConfig().gpuVideo == beforeInvalid);

    for (const auto& action : kPresetActions) {
        assert(aria::ui::AriaUiAction(action.key) == 1);

        auto expected = GpuVideoPreset(action.preset);
        expected.backend = GpuBackend::Vulkan;
        expected.sync = GpuSync::Mailbox;
        assert(config.GetConfig().gpuVideo == expected);

        assert(config.LoadFromFile(configPath.string()));
        assert(config.GetConfig().gpuVideo == expected);
        assert(aria::ui::AriaUiGet("video.backend", &value) == 1);
        assert(value == static_cast<int>(GpuBackend::Vulkan));
        assert(aria::ui::AriaUiGet("video.sync", &value) == 1);
        assert(value == static_cast<int>(GpuSync::Mailbox));
    }

    std::error_code ignored;
    std::filesystem::remove(configPath, ignored);
    return 0;
}
