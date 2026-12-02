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
    TestConfigAtomicReplacement();
    std::cout << "--- All ConfigSystem Tests Passed! ---\n";
    return 0;
}
