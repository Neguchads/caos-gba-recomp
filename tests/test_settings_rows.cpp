#include "config/config_system.hpp"
#include "ui/focus_settings.hpp"
#include "ui/settings_rows.hpp"

#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

int main() {
    namespace fs = std::filesystem;
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto sandbox = fs::temp_directory_path() /
        ("aria-settings-rows-" + std::to_string(stamp));
    fs::create_directories(sandbox);
    const auto config_path = sandbox / "aria_config.ini";

    aria::config::ConfigSystem::Get().ResetToDefaults();
    aria::ui::SetConfigSavePath(config_path.string());
    aria::ui::windowHasFocus = true;

    assert(aria::ui::AriaUiAction("cheats.profile_training"));
    int value = 0;
    assert(aria::ui::AriaUiGet("cheats.enable", &value) && value == 1);
    assert(aria::ui::AriaUiGet("cheats.infinite_hp", &value) && value == 1);
    assert(aria::ui::AriaUiGet("cheats.infinite_mp", &value) && value == 1);

    assert(aria::ui::AriaUiSet("display.pause_unfocused", 1));
    assert(aria::ui::AriaUiSet("audio.mute_unfocused", 1));
    assert(aria::ui::focusSettings.pause && aria::ui::focusSettings.mute);
    aria::ui::windowHasFocus = false;
    assert(aria::ui::PauseForFocus());

    assert(aria::ui::AriaUiSet("display.pause_unfocused", 0));
    assert(!aria::ui::PauseForFocus());
    assert(aria::ui::focusSettings.mute);
    aria::ui::windowHasFocus = true;
    assert(!aria::ui::PauseForFocus());

    assert(aria::ui::AriaUiAction("cheats.profile_normal"));
    assert(aria::ui::AriaUiGet("cheats.enable", &value) && value == 0);
    assert(aria::ui::AriaUiGet("cheats.infinite_hp", &value) && value == 1);
    assert(fs::exists(config_path));
    std::ifstream config(config_path, std::ios::binary);
    const std::string contents((std::istreambuf_iterator<char>(config)),
                               std::istreambuf_iterator<char>());
    assert(contents.find("pauseOnUnfocused = 0") != std::string::npos);
    assert(contents.find("muteOnUnfocused = true") != std::string::npos);
    config.close();

    fs::remove_all(sandbox);
}
