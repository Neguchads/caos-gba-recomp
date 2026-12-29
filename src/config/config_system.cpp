#include "config_system.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <filesystem>
#include <string_view>
#include <iomanip>
#include <limits>


namespace aria::config {

ConfigSystem::ConfigSystem() {
    ResetToDefaults();
}

ConfigSystem& ConfigSystem::Get() {
    static ConfigSystem instance;
    return instance;
}

void ConfigSystem::ResetToDefaults() {
    m_config = AriaConfig{};

    // Default keyboard bindings
    m_config.controls.keyboardBindings["dpad_up"] = 82;     // Up
    m_config.controls.keyboardBindings["dpad_down"] = 81;   // Down
    m_config.controls.keyboardBindings["dpad_left"] = 80;   // Left
    m_config.controls.keyboardBindings["dpad_right"] = 79;  // Right
    m_config.controls.keyboardBindings["jump"] = 29;        // Z (A button)
    m_config.controls.keyboardBindings["attack"] = 27;      // X (B button)
    m_config.controls.keyboardBindings["soul"] = 4;         // A (R shoulder)
    m_config.controls.keyboardBindings["backdash"] = 22;    // S (L shoulder)
    m_config.controls.keyboardBindings["start"] = 40;       // Enter
    m_config.controls.keyboardBindings["select"] = 42;      // Backspace
    m_config.controls.keyboardBindings["rewind"] = 21;      // R
    m_config.controls.keyboardBindings["menu"] = 41;        // Escape
}

namespace {
std::string Trim(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}
int ParseInt(const std::string& value, int minValue, int maxValue) {
    size_t used = 0;
    const int parsed = std::stoi(value, &used);
    if (used != value.size() || parsed < minValue || parsed > maxValue)
        throw std::invalid_argument("integer outside supported range");
    return parsed;
}

float ParseFloat(const std::string& value, float minValue, float maxValue) {
    size_t used = 0;
    const float parsed = std::stof(value, &used);
    if (used != value.size() || !std::isfinite(parsed) || parsed < minValue || parsed > maxValue)
        throw std::invalid_argument("number outside supported range");
    return parsed;
}

bool ParseBool(const std::string& value) {
    if (value == "true" || value == "1") return true;
    if (value == "false" || value == "0") return false;
    throw std::invalid_argument("invalid boolean");
}

using aria::input::BindingDevice;
using aria::input::GameplayBindings;

struct BindingIniDevice {
    BindingDevice device;
    std::string_view prefix;
};

constexpr std::array<BindingIniDevice, aria::input::kBindingDeviceCount> kBindingDevices{{
    {BindingDevice::Keyboard, "keyboard."},
    {BindingDevice::Mouse, "mouse."},
    {BindingDevice::Gamepad, "gamepad."},
}};

// IDs follow the ten GBA KEYINPUT bits, independent of the displayed labels.
constexpr std::array<std::string_view, aria::input::kGameplayActionCount> kBindingActions{
    "a", "b", "select", "start", "right", "left", "up", "down", "r", "l",
};

void ReadGameplayBinding(GameplayBindings& bindings, std::string_view key,
                         const std::string& value) {
    for (const auto& [device, prefix] : kBindingDevices) {
        if (!key.starts_with(prefix)) continue;
        const auto action = std::find(kBindingActions.begin(), kBindingActions.end(),
                                      key.substr(prefix.size()));
        if (action == kBindingActions.end()) return;

        const auto comma = value.find(',');
        if (comma == std::string::npos)
            throw std::invalid_argument("expected primary and secondary bindings");

        const auto bit = static_cast<std::size_t>(action - kBindingActions.begin());
        const int limit = aria::input::BindingCodeLimit(device);
        const int primary = ParseInt(Trim(value.substr(0, comma)), 0, limit);
        const int secondary = ParseInt(Trim(value.substr(comma + 1)), 0, limit);
        if (!bindings.SetLegacy(device, bit, 0, primary) || !bindings.SetLegacy(device, bit, 1, secondary))
            throw std::invalid_argument("invalid gameplay binding");
        return;
    }
}

void WriteGameplayBindings(std::ostream& file, const GameplayBindings& bindings) {
    file << "[GameplayBindings]\n";
    for (const auto& [device, prefix] : kBindingDevices) {
        for (std::size_t bit = 0; bit < kBindingActions.size(); ++bit) {
            const int primary = bindings.Get(device, bit, 0);
            const int secondary = bindings.Get(device, bit, 1);
            if (primary == 0 && secondary == 0) continue;
            file << prefix << kBindingActions[bit] << " = " << primary << ',' << secondary << '\n';
        }
    }
    file << '\n';
}

using namespace aria::graphics;

template <typename Enum>
Enum ParseGpuOption(const std::string& value, Enum last) {
    return static_cast<Enum>(ParseInt(value, 0, static_cast<int>(last)));
}

void ReadGpuVideoOption(GpuVideoConfig& video, const std::string& key, const std::string& value) {
    if (key == "backend") video.backend = ParseGpuOption(value, GpuBackend::Legacy);
    else if (key == "sync") video.sync = ParseGpuOption(value, GpuSync::Adaptive);
    else if (key == "aspect") video.aspect = ParseGpuOption(value, GpuAspect::Integer);
    else if (key == "filter") video.filter = ParseGpuOption(value, GpuScaleFilter::ScaleFxHybrid);
    else if (key == "displayEffect") video.displayEffect = ParseGpuOption(value, GpuDisplayEffect::Lcd);
    else if (key == "scale") video.scale = ParseInt(value, kGpuMinScale, kGpuMaxScale);
    else if (key == "safeArea") video.safeArea = ParseInt(value, kGpuMinSafeArea, kGpuMaxSafeArea);
    else if (key == "brightness") video.brightness = ParseFloat(value, 0.0f, 2.0f);
    else if (key == "contrast") video.contrast = ParseFloat(value, 0.0f, 2.0f);
    else if (key == "saturation") video.saturation = ParseFloat(value, 0.0f, 2.0f);
    else if (key == "gamma") video.gamma = ParseFloat(value, 0.5f, 2.5f);
    else if (key == "temperature") video.temperature = ParseFloat(value, -1.0f, 1.0f);
    else if (key == "vignette") video.vignette = ParseFloat(value, 0.0f, 1.0f);
    else if (key == "sharpness") video.sharpness = ParseFloat(value, 0.0f, 1.0f);
    else if (key == "gdapt") video.gdapt = ParseFloat(value, 0.0f, 1.0f);
    else if (key == "bloom") video.bloom = ParseFloat(value, 0.0f, 1.0f);
}

void WriteGpuVideo(std::ostream& file, const GpuVideoConfig& video) {
    const auto oldPrecision = file.precision();
    file << "[GpuVideo]\n"
         << "backend = " << static_cast<int>(video.backend) << '\n'
         << "sync = " << static_cast<int>(video.sync) << '\n'
         << "aspect = " << static_cast<int>(video.aspect) << '\n'
         << "filter = " << static_cast<int>(video.filter) << '\n'
         << "displayEffect = " << static_cast<int>(video.displayEffect) << '\n'
         << "scale = " << video.scale << '\n'
         << "safeArea = " << video.safeArea << '\n'
         << std::setprecision(std::numeric_limits<float>::max_digits10)
         << "brightness = " << video.brightness << '\n'
         << "contrast = " << video.contrast << '\n'
         << "saturation = " << video.saturation << '\n'
         << "gamma = " << video.gamma << '\n'
         << "temperature = " << video.temperature << '\n'
         << "vignette = " << video.vignette << '\n'
         << "sharpness = " << video.sharpness << '\n'
         << "gdapt = " << video.gdapt << '\n'
         << "bloom = " << video.bloom << "\n\n";
    file.precision(oldPrecision);

}
} // namespace

bool ConfigSystem::LoadFromFile(const std::string& configPath) {
    std::ifstream file(configPath);
    if (!file.is_open()) {
        return false;
    }

    AriaConfig candidate = m_config;
    // Old profiles continue to use the host's existing defaults and keybinds.ini.
    // A GameplayBindings section is a complete override, even when empty.
    candidate.controls.customized = false;
    candidate.controls.gameplayBindings.Clear();
    std::string line;
    size_t lineNumber = 0;
    bool hasDisplayVsync = false;
    bool hasGpuSync = false;
    try {
    std::string currentSection;

    while (std::getline(file, line)) {
        ++lineNumber;
        std::string trimmed = Trim(line);
        if (trimmed.empty() || trimmed[0] == '#' || trimmed[0] == ';') continue;

        if (trimmed.front() == '[' && trimmed.back() == ']') {
            currentSection = trimmed.substr(1, trimmed.size() - 2);
            if (currentSection == "GameplayBindings") candidate.controls.customized = true;
            continue;
        }

        auto eqPos = trimmed.find('=');
        if (eqPos != std::string::npos) {
            std::string key = Trim(trimmed.substr(0, eqPos));
            std::string val = Trim(trimmed.substr(eqPos + 1));

            if (currentSection == "Paths") {
                if (key == "romPath") candidate.paths.romPath = val;
                else if (key == "biosPath") candidate.paths.biosPath = val;
                else if (key == "saveDirectory") candidate.paths.saveDirectory = val;
            } else if (currentSection == "Display") {
                if (key == "menuPortuguese") candidate.display.menuPortuguese = ParseBool(val);
                if (key == "pauseOnUnfocused") candidate.display.pauseOnUnfocused = ParseBool(val);
                if (key == "menuTheme") candidate.display.menuTheme = ParseInt(val, 0, 2);
                else if (key == "windowWidth") candidate.display.windowWidth = ParseInt(val, 240, 16384);
                else if (key == "windowHeight") candidate.display.windowHeight = ParseInt(val, 160, 16384);
                else if (key == "fullscreen") candidate.display.fullscreen = ParseBool(val);
                else if (key == "borderless") candidate.display.borderless = ParseBool(val);
                else if (key == "vsync") {
                    candidate.display.vsync = ParseBool(val);
                    hasDisplayVsync = true;
                }
                else if (key == "targetRefreshRate") candidate.display.targetRefreshRate = ParseInt(val, 30, 1000);
                else if (key == "frameInterpolation") candidate.display.frameInterpolation = ParseBool(val);
                else if (key == "integerScaling") candidate.display.integerScaling = ParseBool(val);
                else if (key == "aspectRatio") candidate.display.aspectRatio = static_cast<AspectRatioMode>(ParseInt(val, 0, 4));
                else if (key == "colorMode") candidate.display.colorMode = static_cast<ColorCorrectionMode>(ParseInt(val, 0, 2));
                else if (key == "displayFilter") candidate.display.displayFilter = static_cast<DisplayFilter>(ParseInt(val, 0, 4));
            } else if (currentSection == "GpuVideo") {
                ReadGpuVideoOption(candidate.gpuVideo, key, val);
                if (key == "sync") hasGpuSync = true;
            } else if (currentSection == "Graphics") {
                if (key == "adaptiveWidescreen") candidate.graphics.adaptiveWidescreen = ParseBool(val);
                else if (key == "hdBackgrounds") candidate.graphics.hdBackgrounds = ParseBool(val);
                else if (key == "hdFonts") candidate.graphics.hdFonts = ParseBool(val);
                else if (key == "hdDialogueBox") candidate.graphics.hdDialogueBox = ParseBool(val);
                else if (key == "hdUI") candidate.graphics.hdUI = ParseBool(val);
                else if (key == "enableHdPack") candidate.graphics.enableHdPack = ParseBool(val);
            } else if (currentSection == "Audio") {
                if (key == "mode") candidate.audio.mode = static_cast<AudioMode>(ParseInt(val, 0, 2));
                else if (key == "masterVolume") candidate.audio.masterVolume = ParseFloat(val, 0.0f, 1.0f);
                else if (key == "musicVolume") candidate.audio.musicVolume = ParseFloat(val, 0.0f, 1.0f);
                else if (key == "sfxVolume") candidate.audio.sfxVolume = ParseFloat(val, 0.0f, 1.0f);
                else if (key == "muteOnUnfocused") candidate.audio.muteOnUnfocused = ParseBool(val);
            } else if (currentSection == "Controls") {
                if (key == "analogToDpad") candidate.controls.analogToDpad = ParseBool(val);
                else if (key == "analogDeadzone") candidate.controls.analogDeadzone = ParseFloat(val, 0.0f, 0.95f);
            } else if (currentSection == "GameplayBindings") {
                ReadGameplayBinding(candidate.controls.gameplayBindings, key, val);
            } else if (currentSection == "Gameplay") {
                if (key == "enableQuickLoadouts") candidate.gameplay.enableQuickLoadouts = ParseBool(val);
                else if (key == "quickLoadoutSlots") candidate.gameplay.quickLoadoutSlots = ParseInt(val, 2, 3);
                else if (key == "fixLuckStat") candidate.gameplay.fixLuckStat = ParseBool(val);
                else if (key == "farmPitySystem") candidate.gameplay.farmPitySystem = ParseBool(val);
                else if (key == "soulPityThreshold") candidate.gameplay.soulPityThreshold = ParseInt(val, 5, 100);
                else if (key == "soulDropMultiplier") candidate.gameplay.soulDropMultiplier = ParseFloat(val, 0.0f, 16.0f);
                else if (key == "itemDropMultiplier") candidate.gameplay.itemDropMultiplier = ParseFloat(val, 0.0f, 16.0f);
                else if (key == "transparentMiniMap") candidate.gameplay.transparentMiniMap = ParseBool(val);
                else if (key == "miniMapOpacity") candidate.gameplay.miniMapOpacity = ParseFloat(val, 0.0f, 1.0f);
                else if (key == "enemySoulIndicators") candidate.gameplay.enemySoulIndicators = ParseBool(val);
                else if (key == "fastDoorTransitions") candidate.gameplay.fastDoorTransitions = ParseBool(val);
                else if (key == "fastText") candidate.gameplay.fastText = ParseBool(val);
                else if (key == "cutsceneFastForward") candidate.gameplay.cutsceneFastForward = ParseBool(val);
                else if (key == "skipIntro") candidate.gameplay.skipIntro = ParseBool(val);
                else if (key == "skipSeenCutscenes") candidate.gameplay.skipSeenCutscenes = ParseBool(val);
            } else if (currentSection == "Cheats") {
                if (key == "enableCheats") candidate.cheats.enableCheats = ParseBool(val);
                else if (key == "infiniteHP") candidate.cheats.infiniteHP = ParseBool(val);
                else if (key == "infiniteMP") candidate.cheats.infiniteMP = ParseBool(val);
                else if (key == "expMultiplier") candidate.cheats.expMultiplier = ParseFloat(val, 1.0f, 16.0f);
                else if (key == "targetLevel") candidate.cheats.targetLevel = ParseInt(val, 1, 99);
            } else if (currentSection == "Developer") {
                if (key == "showRoomId") candidate.developer.showRoomId = ParseBool(val);
            } else if (currentSection == "Rewind") {
                if (key == "enableRewind") candidate.rewind.enableRewind = ParseBool(val);
                else if (key == "bufferDurationSeconds") candidate.rewind.bufferDurationSeconds = ParseInt(val, 1, 60);
            }
        }
    }

    } catch (const std::invalid_argument&) {
        std::cerr << "[ERROR] Invalid configuration value on line " << lineNumber << "\n";
        return false;
    } catch (const std::out_of_range&) {
        std::cerr << "[ERROR] Configuration value out of range on line " << lineNumber << "\n";
        return false;
    }
    if (file.bad()) return false;
    if (hasDisplayVsync && !hasGpuSync)
        candidate.gpuVideo.sync = candidate.display.vsync ? GpuSync::Vsync : GpuSync::Immediate;
    m_config = std::move(candidate);
    return true;
}

bool ConfigSystem::SaveToFile(const std::string& configPath) const {
    namespace fs = std::filesystem;
    const fs::path target(configPath);
    // Use a sibling lock directory to keep staging on the same filesystem.
    // A previous interrupted save is not silently overwritten.
    const fs::path staging = target.string() + ".write-lock";
    std::error_code ec;
    if (!fs::create_directory(staging, ec) || ec) return false;
    struct Cleanup {
        fs::path path;
        ~Cleanup() { std::error_code ignored; fs::remove_all(path, ignored); }
    } cleanup{staging};
    const auto temp = staging / "config.tmp";
    std::ofstream file(temp);
    if (!file.is_open()) return false;

    file << "# AriaRecomp Configuration File\n\n";

    file << "[Paths]\n";
    file << "romPath = " << m_config.paths.romPath << "\n";
    file << "biosPath = " << m_config.paths.biosPath << "\n";
    file << "saveDirectory = " << m_config.paths.saveDirectory << "\n\n";

    file << "[Display]\n";
    file << "menuPortuguese = " << m_config.display.menuPortuguese << "\n";
    file << "pauseOnUnfocused = " << m_config.display.pauseOnUnfocused << "\n";
    file << "menuTheme = " << m_config.display.menuTheme << "\n";
    file << "windowWidth = " << m_config.display.windowWidth << "\n";
    file << "windowHeight = " << m_config.display.windowHeight << "\n";
    file << "fullscreen = " << (m_config.display.fullscreen ? "true" : "false") << "\n";
    file << "borderless = " << (m_config.display.borderless ? "true" : "false") << "\n";
    file << "vsync = " << (m_config.display.vsync ? "true" : "false") << "\n";
    file << "targetRefreshRate = " << m_config.display.targetRefreshRate << "\n";
    file << "frameInterpolation = " << (m_config.display.frameInterpolation ? "true" : "false") << "\n";
    file << "integerScaling = " << (m_config.display.integerScaling ? "true" : "false") << "\n";
    file << "aspectRatio = " << static_cast<int>(m_config.display.aspectRatio) << "\n";
    file << "colorMode = " << static_cast<int>(m_config.display.colorMode) << "\n";
    file << "displayFilter = " << static_cast<int>(m_config.display.displayFilter) << "\n\n";

    WriteGpuVideo(file, m_config.gpuVideo);

    file << "[Graphics]\n";
    file << "adaptiveWidescreen = " << (m_config.graphics.adaptiveWidescreen ? "true" : "false") << "\n";
    file << "hdBackgrounds = " << (m_config.graphics.hdBackgrounds ? "true" : "false") << "\n";
    file << "hdFonts = " << (m_config.graphics.hdFonts ? "true" : "false") << "\n";
    file << "hdDialogueBox = " << (m_config.graphics.hdDialogueBox ? "true" : "false") << "\n";
    file << "hdUI = " << (m_config.graphics.hdUI ? "true" : "false") << "\n";
    file << "enableHdPack = " << (m_config.graphics.enableHdPack ? "true" : "false") << "\n\n";

    file << "[Audio]\n";
    file << "mode = " << static_cast<int>(m_config.audio.mode) << "\n";
    file << "masterVolume = " << m_config.audio.masterVolume << "\n";
    file << "musicVolume = " << m_config.audio.musicVolume << "\n";
    file << "sfxVolume = " << m_config.audio.sfxVolume << "\n";
    file << "muteOnUnfocused = " << (m_config.audio.muteOnUnfocused ? "true" : "false") << "\n\n";

    file << "[Controls]\n";
    file << "analogToDpad = " << (m_config.controls.analogToDpad ? "true" : "false") << "\n";
    file << "analogDeadzone = " << m_config.controls.analogDeadzone << "\n\n";

    if (m_config.controls.customized)
        WriteGameplayBindings(file, m_config.controls.gameplayBindings);

    file << "[Gameplay]\n";
    file << "enableQuickLoadouts = " << (m_config.gameplay.enableQuickLoadouts ? "true" : "false") << "\n";
    file << "quickLoadoutSlots = " << m_config.gameplay.quickLoadoutSlots << "\n";
    file << "fixLuckStat = " << (m_config.gameplay.fixLuckStat ? "true" : "false") << "\n";
    file << "farmPitySystem = " << (m_config.gameplay.farmPitySystem ? "true" : "false") << "\n";
    file << "soulPityThreshold = " << m_config.gameplay.soulPityThreshold << "\n";
    file << "soulDropMultiplier = " << m_config.gameplay.soulDropMultiplier << "\n";
    file << "itemDropMultiplier = " << m_config.gameplay.itemDropMultiplier << "\n";
    file << "transparentMiniMap = " << (m_config.gameplay.transparentMiniMap ? "true" : "false") << "\n";
    file << "miniMapOpacity = " << m_config.gameplay.miniMapOpacity << "\n";
    file << "enemySoulIndicators = " << (m_config.gameplay.enemySoulIndicators ? "true" : "false") << "\n";
    file << "fastDoorTransitions = " << (m_config.gameplay.fastDoorTransitions ? "true" : "false") << "\n";
    file << "fastText = " << (m_config.gameplay.fastText ? "true" : "false") << "\n";
    file << "cutsceneFastForward = " << (m_config.gameplay.cutsceneFastForward ? "true" : "false") << "\n";
    file << "skipIntro = " << (m_config.gameplay.skipIntro ? "true" : "false") << "\n";
    file << "skipSeenCutscenes = " << (m_config.gameplay.skipSeenCutscenes ? "true" : "false") << "\n\n";

    file << "[Cheats]\n";
    file << "enableCheats = " << (m_config.cheats.enableCheats ? "true" : "false") << "\n";
    file << "infiniteHP = " << (m_config.cheats.infiniteHP ? "true" : "false") << "\n";
    file << "infiniteMP = " << (m_config.cheats.infiniteMP ? "true" : "false") << "\n";
    file << "expMultiplier = " << m_config.cheats.expMultiplier << "\n";
    file << "targetLevel = " << m_config.cheats.targetLevel << "\n\n";

    file << "[Developer]\n";
    file << "showRoomId = " << (m_config.developer.showRoomId ? "true" : "false") << "\n\n";

    file << "[Rewind]\n";
    file << "enableRewind = " << (m_config.rewind.enableRewind ? "true" : "false") << "\n";
    file << "bufferDurationSeconds = " << m_config.rewind.bufferDurationSeconds << "\n";

    file.flush();
    if (!file) return false;
    file.close();
    if (file.fail()) return false;
    // Never remove the original first; failure leaves the last file intact.
    fs::rename(temp, target, ec);
    return !ec;
}

} // namespace aria::config
