#include <iostream>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <filesystem>
#include <iterator>
#include "../src/config/config_system.hpp"

void TestDefaultConfig() {
    auto& cfg = aria::config::ConfigSystem::Get();
    cfg.ResetToDefaults();

    assert(cfg.GetConfig().display.windowWidth == 960);
    assert(cfg.GetConfig().display.windowHeight == 640);
    assert(cfg.GetConfig().display.vsync == true);
    assert(!cfg.GetConfig().display.menuPortuguese);
    assert(cfg.GetConfig().rewind.enableRewind == true);
    assert(cfg.GetConfig().rewind.bufferDurationSeconds == 10);
    assert(cfg.GetConfig().cheats.enableCheats == false);

    assert(!cfg.GetConfig().gameplay.fixLuckStat);
    assert(!cfg.GetConfig().gameplay.farmPitySystem);
    assert(!cfg.GetConfig().gameplay.enableQuickLoadouts);
    assert(!cfg.GetConfig().graphics.hdFonts);
    std::cout << "[PASS] TestDefaultConfig\n";
}

void TestConfigSaveLoadRoundtrip() {
    auto& cfg = aria::config::ConfigSystem::Get();
    cfg.ResetToDefaults();

    // Modify some values
    cfg.GetConfig().display.windowWidth = 1920;
    cfg.GetConfig().display.menuTheme = 1;
    cfg.GetConfig().display.menuPortuguese = true;
    cfg.GetConfig().display.pauseOnUnfocused = true;
    cfg.GetConfig().audio.muteOnUnfocused = false;
    cfg.GetConfig().developer.showRoomId = true;
    cfg.GetConfig().display.windowHeight = 1080;
    cfg.GetConfig().display.targetRefreshRate = 144;
    cfg.GetConfig().display.frameInterpolation = true;
    cfg.GetConfig().gameplay.fastText = true;
    cfg.GetConfig().gameplay.soulDropMultiplier = 2.5f;

    const std::string tempFile = "test_config_temp.ini";
    bool saved = cfg.SaveToFile(tempFile);
    assert(saved);

    // Reset and reload
    cfg.ResetToDefaults();
    assert(cfg.GetConfig().display.windowWidth == 960);

    bool loaded = cfg.LoadFromFile(tempFile);
    assert(loaded);

    assert(cfg.GetConfig().display.windowWidth == 1920);
    assert(cfg.GetConfig().display.menuTheme == 1);
    assert(cfg.GetConfig().display.menuPortuguese);
    assert(cfg.GetConfig().display.pauseOnUnfocused);
    assert(!cfg.GetConfig().audio.muteOnUnfocused);
    assert(cfg.GetConfig().developer.showRoomId);
    assert(cfg.GetConfig().display.windowHeight == 1080);
    assert(cfg.GetConfig().display.targetRefreshRate == 144);
    assert(cfg.GetConfig().display.frameInterpolation == true);
    assert(cfg.GetConfig().gameplay.fastText == true);
    assert(cfg.GetConfig().gameplay.soulDropMultiplier == 2.5f);

    std::remove(tempFile.c_str());
    std::cout << "[PASS] TestConfigSaveLoadRoundtrip\n";
}

void TestMalformedConfigIsTransactional() {
    auto& cfg = aria::config::ConfigSystem::Get();
    cfg.ResetToDefaults();
    const std::string path = "test_config_invalid.ini";
    for (const char* bad : {"windowWidth = 123junk", "aspectRatio = 999",
                             "windowHeight = -1", "fullscreen = maybe",
                             "targetRefreshRate = 999999999999999999"}) {
        { std::ofstream out(path); out << "[Display]\nwindowWidth = 1920\n" << bad << "\n"; }
        assert(!cfg.LoadFromFile(path));
        assert(cfg.GetConfig().display.windowWidth == 960);
    }
    { std::ofstream out(path); out << "[Audio]\nmasterVolume = nan\n"; }
    assert(!cfg.LoadFromFile(path));
    assert(cfg.GetConfig().audio.masterVolume == 1.0f);
    std::remove(path.c_str());
}

void TestGpuVideoPresets() {
    using namespace aria::graphics;
    static_assert(GpuVideoPreset(GpuPreset::Authentic) == GpuVideoConfig{});
    static_assert(kGpuPresetCount == 6);
    assert(GpuVideoPreset(GpuPreset::Handheld).displayEffect == GpuDisplayEffect::Lcd);
    assert(GpuVideoPreset(GpuPreset::Crt).displayEffect == GpuDisplayEffect::Crt);
    assert(GpuVideoPreset(GpuPreset::Crisp).filter == GpuScaleFilter::PixelAA);
    assert(GpuVideoPreset(GpuPreset::Vibrant).saturation > 1.0f);
    assert(GpuVideoPreset(GpuPreset::Cinema).vignette > 0.0f);
    for (std::size_t i = 0; i < kGpuPresetCount; ++i) {
        const auto preset = GpuVideoPreset(static_cast<GpuPreset>(i));
        for (std::size_t j = 0; j < i; ++j)
            assert(preset != GpuVideoPreset(static_cast<GpuPreset>(j)));
    }
}

void TestGpuVideoPersistence() {
    using namespace aria::graphics;
    auto& cfg = aria::config::ConfigSystem::Get();
    cfg.ResetToDefaults();
    auto expected = GpuVideoPreset(GpuPreset::Vibrant);
    expected.backend = GpuBackend::Vulkan;
    expected.sync = GpuSync::Mailbox;
    expected.aspect = GpuAspect::Integer;
    expected.filter = GpuScaleFilter::ScaleFxHybrid;
    expected.displayEffect = GpuDisplayEffect::Crt;
    expected.scale = 6;
    expected.safeArea = 10;
    expected.brightness = 1.1234567f;
    expected.gamma = 0.5f;
    expected.temperature = -0.25f;
    expected.vignette = 0.15f;
    expected.sharpness = 1.0f;
    cfg.GetConfig().gpuVideo = expected;
    cfg.GetConfig().display.vsync = false;
    const std::string path = "test_gpu_video_config.ini";
    assert(cfg.SaveToFile(path));

    cfg.ResetToDefaults();
    assert(cfg.GetConfig().gpuVideo == GpuVideoConfig{});
    assert(cfg.LoadFromFile(path));
    assert(cfg.GetConfig().gpuVideo == expected);
    assert(!cfg.GetConfig().display.vsync);

    for (const char* bad : {"backend = 4", "sync = -1", "aspect = 4", "filter = 8",
                            "displayEffect = 4", "scale = 1", "scale = 7",
                            "safeArea = -1", "safeArea = 11", "brightness = -0.01",
                            "contrast = 2.01", "saturation = inf", "gamma = nan",
                            "gamma = 0.49", "gamma = 2.51", "temperature = -1.01",
                            "vignette = 1.1", "sharpness = -1", "gdapt = 1.01",
                            "bloom = 0.4junk"}) {
        { std::ofstream out(path); out << "[GpuVideo]\nsafeArea = 0\n" << bad << '\n'; }
        assert(!cfg.LoadFromFile(path));
        assert(cfg.GetConfig().gpuVideo == expected);
    }

    // A profile created before the GPU section preserves its vsync choice.
    { std::ofstream out(path); out << "[Display]\nvsync = false\nwindowWidth = 1280\n"; }
    cfg.ResetToDefaults();
    assert(cfg.LoadFromFile(path));
    auto legacy = GpuVideoConfig{};
    legacy.sync = GpuSync::Immediate;
    assert(cfg.GetConfig().gpuVideo == legacy);
    assert(!cfg.GetConfig().display.vsync);
    assert(cfg.GetConfig().display.windowWidth == 1280);

    std::remove(path.c_str());
}

void TestConfigAtomicReplacement() {
    namespace fs = std::filesystem;
    auto& cfg = aria::config::ConfigSystem::Get();
    cfg.ResetToDefaults();
    const std::string path = "test_config_replace.ini";
    fs::remove_all(path + ".write-lock");
    assert(cfg.SaveToFile(path));
    cfg.GetConfig().display.windowWidth = 1280;
    assert(cfg.SaveToFile(path));
    cfg.ResetToDefaults();
    assert(cfg.LoadFromFile(path));
    assert(cfg.GetConfig().display.windowWidth == 1280);
    auto read = [&] {
        std::ifstream in(path, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(in), {});
    };
    const auto before = read();
    assert(fs::create_directory(path + ".write-lock"));
    cfg.GetConfig().display.windowWidth = 1920;
    assert(!cfg.SaveToFile(path));
    assert(read() == before);
    fs::remove_all(path + ".write-lock");
    fs::remove(path);
}

int main() {
    std::cout << "--- Running ConfigSystem Unit Tests ---\n";
    TestDefaultConfig();
    TestConfigSaveLoadRoundtrip();
    TestMalformedConfigIsTransactional();
    TestGpuVideoPresets();
    TestGpuVideoPersistence();
    TestConfigAtomicReplacement();
    std::cout << "--- All ConfigSystem Tests Passed! ---\n";
    return 0;
}
