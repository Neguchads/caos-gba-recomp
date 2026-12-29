#include "core/save_interop.hpp"
#include "ui/settings_rows.hpp"
#include "core/save_interop.hpp"
#include "ui/settings_rows.hpp"
#include "ui/aria_i18n.hpp"
#include "ui/focus_settings.hpp"
#include "ui/ram_editor.hpp"
#include "ui/gameplay_control_capture.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cctype>
#include <cstring>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <type_traits>
#include <cstring>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <type_traits>

#include "config/config_system.hpp"
#include "gameplay/cheat_system.hpp"
#include "gameplay/grant_system.hpp"
#include "gameplay/qol_system.hpp"
#include "graphics/gpu_video_config.hpp"

#include "recomp_runtime_ui.h"

namespace aria::ui {
namespace {

std::string& ConfigSavePath() {
    static std::string path = "aria_config.ini";
    return path;
}

std::string& SaveTransferPath() {
    static std::string path = "aria.sav";
    return path;
}

// Pushes the live config into the systems that read it once per frame.
// ui_set's write-through has to reach these directly: gbarecomp never wires
// recomp-ui's own `save` callback (runtime.cpp only sets get/set/action/
// is_enabled and the text pair), so nothing else re-synchronizes them.
void PushConfigToSystems() {
    auto& cfg = aria::config::ConfigSystem::Get().GetConfig();
    focusSettings = {cfg.display.pauseOnUnfocused, cfg.audio.muteOnUnfocused};
    if (!cfg.cheats.enableCheats) ramEditor.OnFrame({}, false);
    aria::gameplay::CheatSystem::Get().SetConfig(cfg.cheats);
    aria::gameplay::QolSystem::Get().SetConfig(cfg.gameplay);
}

void SaveConfig() {
    if (!aria::config::ConfigSystem::Get().SaveToFile(ConfigSavePath()))
        std::cerr << "[WARN] Settings are session-only because persistence failed.\n";
    PushConfigToSystems();
}

constexpr const char* kKeyCheatsEnable     = "cheats.enable";
constexpr const char* kKeyCheatsInfiniteHp = "cheats.infinite_hp";
constexpr const char* kKeyCheatsInfiniteMp = "cheats.infinite_mp";

// Level-up cheats: two one-shot actions sharing a single INT row that holds
// the "set to target" destination level.
constexpr const char* kKeyCheatsLevelUpOne    = "cheats.level_up_one";
constexpr const char* kKeyCheatsTargetLevel   = "cheats.target_level";
constexpr const char* kKeyCheatsSetLevel      = "cheats.set_level";
constexpr const char* kKeySettingsDefaults    = "aria.settings.defaults";
constexpr const char* kKeySaveBackup          = "aria.sram.backup";

// One-shot grants. These are action rows, not toggles: activating one queues
// a single edit of the save block, applied on the next game frame.
constexpr const char* kKeyGrantBulletSouls   = "cheats.grant_bullet_souls";
constexpr const char* kKeyGrantGuardianSouls = "cheats.grant_guardian_souls";
constexpr const char* kKeyGrantEnchantSouls  = "cheats.grant_enchant_souls";
constexpr const char* kKeyGrantAbilitySouls  = "cheats.grant_ability_souls";
constexpr const char* kKeyGrantWeapons       = "cheats.grant_weapons";
constexpr const char* kKeyGrantArmor         = "cheats.grant_armor";
constexpr const char* kKeyGrantConsumables   = "cheats.grant_consumables";
constexpr const char* kKeyRevealMap          = "cheats.reveal_map";

// Quality of Life & Modern Gameplay
constexpr const char* kKeyQolQuickLoadouts   = "gameplay.quick_loadouts";
constexpr const char* kKeyQolFixLuck         = "gameplay.fix_luck";
constexpr const char* kKeyQolSoulPity        = "gameplay.soul_pity";
constexpr const char* kKeyQolPityThreshold   = "gameplay.pity_threshold";
constexpr const char* kKeyQolMiniMap         = "gameplay.transparent_minimap";
constexpr const char* kKeyQolSoulIndicators  = "gameplay.soul_indicators";
constexpr const char* kKeyQolFastDoors       = "gameplay.fast_doors";
constexpr const char* kKeyQolFastText        = "gameplay.fast_text";
constexpr const char* kKeyQolCutsceneFf      = "gameplay.cutscene_ff";

// Display & Graphics
constexpr const char* kKeyDisplayIntegerScaling      = "display.integer_scaling";
constexpr const char* kKeyDisplayFilter              = "display.filter";
constexpr const char* kKeyGraphicsAdaptiveWidescreen = "graphics.adaptive_widescreen";
constexpr const char* kKeyGraphicsHdBackground      = "graphics.hd_background";
constexpr const char* kKeyGraphicsHdFonts            = "graphics.hd_fonts";
constexpr const char* kKeyGraphicsHdDialogue         = "graphics.hd_dialogue";

const char* const kDisplayFilterChoices[] = {
    "None",
    "GBA LCD Grid",
    "AGS-001 Frontlit",
    "AGS-101 Backlit",
    "CRT Aperture Grille",
};

const char* const kMenuThemes[] = {"CDOS / Blue & Crimson", "Tech / Cyan", "High contrast"};
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
using graphics::GpuVideoConfig;

struct GpuSetting {
    RecompRuntimeUiItem row;
    int (*read)(const GpuVideoConfig&);
    void (*write)(GpuVideoConfig&, int);
};

// The menu ABI uses integers. Float settings are displayed in percent.
template <auto Member>
constexpr GpuSetting MakeGpuSetting(RecompRuntimeUiItem row) {
    using Value = std::remove_cvref_t<decltype(GpuVideoConfig{}.*Member)>;
    return {
        row,
        [](const GpuVideoConfig& config) {
            if constexpr (std::is_floating_point_v<Value>)
                return static_cast<int>(std::lround((config.*Member) * 100.0f));
            else
                return static_cast<int>(config.*Member);
        },
        [](GpuVideoConfig& config, int value) {
            if constexpr (std::is_floating_point_v<Value>)
                config.*Member = static_cast<Value>(value) / 100.0f;
            else
                config.*Member = static_cast<Value>(value);
        },
    };
}

template <auto Member, std::size_t Count>
constexpr GpuSetting GpuChoice(const char* key, const char* section, const char* label,
                               const char* description, const char* const (&choices)[Count],
                               int firstValue = 0) {
    return MakeGpuSetting<Member>({key, section, label, description, RECOMP_RUNTIME_UI_CHOICE,
        firstValue, firstValue + static_cast<int>(Count) - 1, 1, choices, Count, nullptr});
}

template <auto Member>
constexpr GpuSetting GpuNumber(const char* key, const char* section, const char* label,
                               const char* description, int minimum, int maximum, int step) {
    return MakeGpuSetting<Member>({key, section, label, description, RECOMP_RUNTIME_UI_INT,
        minimum, maximum, step, nullptr, 0, nullptr});
}

constexpr const char* kGpuBackendChoices[] = {
    "Automatic", "Direct3D 12", "Vulkan", "Legacy SDL renderer",
};
constexpr const char* kGpuSyncChoices[] = {"Immediate", "VSync", "Mailbox", "Adaptive VSync"};
constexpr const char* kGpuAspectChoices[] = {"Authentic", "Widescreen source fit", "Stretch", "Integer"};
constexpr const char* kGpuFilterChoices[] = {
    "Nearest", "Linear", "Pixellate (approx.)", "Pixel-AA (approx.)", "Bandlimited (approx.)",
    "MMPX (approx.)", "OmniScale (approx.)", "ScaleFX-Hybrid (approx.)",
};
constexpr const char* kGpuEffectChoices[] = {"None", "Scanlines", "CRT", "LCD"};
constexpr const char* kGpuScaleChoices[] = {"2x", "3x", "4x", "5x", "6x"};
static_assert(std::size(kGpuBackendChoices) == static_cast<int>(graphics::GpuBackend::Legacy) + 1);
static_assert(std::size(kGpuSyncChoices) == static_cast<int>(graphics::GpuSync::Adaptive) + 1);
static_assert(std::size(kGpuAspectChoices) == static_cast<int>(graphics::GpuAspect::Integer) + 1);
static_assert(std::size(kGpuFilterChoices) == static_cast<int>(graphics::GpuScaleFilter::ScaleFxHybrid) + 1);
static_assert(std::size(kGpuEffectChoices) == static_cast<int>(graphics::GpuDisplayEffect::Lcd) + 1);
static_assert(std::size(kGpuScaleChoices) == graphics::kGpuMaxScale - graphics::kGpuMinScale + 1);

constexpr GpuSetting kGpuSettings[] = {
    GpuChoice<&GpuVideoConfig::backend>("video.backend", "Display", "Graphics backend",
        "Choose the renderer used after restarting the game.", kGpuBackendChoices),
    GpuChoice<&GpuVideoConfig::sync>("video.sync", "Display", "Presentation sync",
        "Choose when completed frames are presented.", kGpuSyncChoices),
    GpuChoice<&GpuVideoConfig::aspect>("video.aspect", "Display", "GPU aspect mode",
        "Fits an expanded widescreen game view. A native 240x160 source keeps its undistorted 3:2 ratio; enable adaptive widescreen separately to reveal more of the room.",
        kGpuAspectChoices),
    GpuChoice<&GpuVideoConfig::scale>("video.scale", "Display", "Upscale factor",
        "Used by Integer aspect mode; other modes fit the frame to the available area.",
        kGpuScaleChoices, graphics::kGpuMinScale),
    GpuNumber<&GpuVideoConfig::safeArea>("video.safe_area", "Display", "Safe area (%)",
        "Inset the picture from the window edges.", graphics::kGpuMinSafeArea, graphics::kGpuMaxSafeArea, 1),
    GpuChoice<&GpuVideoConfig::filter>("video.filter", "HD Graphics", "Upscale filter",
        "Choose a reconstruction kernel; named advanced filters are single-pass approximations.",
        kGpuFilterChoices),
    GpuChoice<&GpuVideoConfig::displayEffect>("video.display_effect", "HD Graphics", "Screen effect",
        "Simulate scanlines, a CRT or an LCD panel.", kGpuEffectChoices),
    GpuNumber<&GpuVideoConfig::brightness>("video.brightness", "HD Graphics", "Brightness (%)",
        "Adjust the overall light level.", 0, 200, 5),
    GpuNumber<&GpuVideoConfig::contrast>("video.contrast", "HD Graphics", "Contrast (%)",
        "Adjust the separation between dark and bright tones.", 0, 200, 5),
    GpuNumber<&GpuVideoConfig::saturation>("video.saturation", "HD Graphics", "Saturation (%)",
        "Adjust color intensity.", 0, 200, 5),
    GpuNumber<&GpuVideoConfig::gamma>("video.gamma", "HD Graphics", "Gamma (%)",
        "Adjust midtones while keeping black and white fixed.", 50, 250, 5),
    GpuNumber<&GpuVideoConfig::temperature>("video.temperature", "HD Graphics", "Color temperature (%)",
        "Choose cooler or warmer colors.", -100, 100, 5),
    GpuNumber<&GpuVideoConfig::vignette>("video.vignette", "HD Graphics", "Vignette (%)",
        "Darken the picture toward its edges.", 0, 100, 5),
    GpuNumber<&GpuVideoConfig::sharpness>("video.sharpness", "HD Graphics", "Sharpness (%)",
        "Emphasize pixel edges.", 0, 100, 5),
    GpuNumber<&GpuVideoConfig::gdapt>("video.gdapt", "HD Graphics", "GDAPT (%)",
        "Adjust the strength of dithering recovery.", 0, 100, 5),
    GpuNumber<&GpuVideoConfig::bloom>("video.bloom", "HD Graphics", "Bloom (%)",
        "Adjust the spread of bright pixels.", 0, 100, 5),
};

struct GpuPresetAction {
    RecompRuntimeUiItem row;
    graphics::GpuPreset preset;
};

constexpr GpuPresetAction GpuPresetRow(const char* key, const char* label, const char* description,
                                       graphics::GpuPreset preset) {
    return {{key, "HD Graphics", label, description, RECOMP_RUNTIME_UI_ACTION,
        0, 0, 0, nullptr, 0, nullptr}, preset};
}

constexpr GpuPresetAction kGpuPresetActions[] = {
    GpuPresetRow("video.preset.authentic", "Authentic preset",
        "Restore the original color and pixel presentation.", graphics::GpuPreset::Authentic),
    GpuPresetRow("video.preset.handheld", "Handheld preset",
        "Simulate the look of a handheld LCD.", graphics::GpuPreset::Handheld),
    GpuPresetRow("video.preset.crt", "CRT preset",
        "Apply scanline and phosphor effects.", graphics::GpuPreset::Crt),
    GpuPresetRow("video.preset.crisp", "Crisp preset",
        "Enhance edges while scaling the game frame.", graphics::GpuPreset::Crisp),
    GpuPresetRow("video.preset.vibrant", "Vibrant preset",
        "Increase color intensity and contrast.", graphics::GpuPreset::Vibrant),
    GpuPresetRow("video.preset.cinema", "Cinema preset",
        "Apply softer edges and a vignette.", graphics::GpuPreset::Cinema),
};
static_assert(std::size(kGpuPresetActions) == graphics::kGpuPresetCount);

const GpuSetting* FindGpuSetting(const char* key) {
    if (std::strncmp(key, "video.", 6) != 0) return nullptr;
    for (const auto& setting : kGpuSettings) {
        if (std::strcmp(key, setting.row.key) == 0) return &setting;
    }
    return nullptr;
}

bool SaveGpuSettings(const GpuVideoConfig& next) {
    auto& config = aria::config::ConfigSystem::Get();
    auto& current = config.GetConfig().gpuVideo;
    const auto previous = current;
    current = next;
    if (config.SaveToFile(ConfigSavePath())) return true;
    current = previous;
    std::cerr << "[WARN] Could not save GPU video settings.\n";
    return false;
}
#endif

const char* const kLanguages[] = {"English", "Português (Brasil)"};
const RecompRuntimeUiItem kOtherItems[] = {
    {"controls.analog_dpad", "Controls", "Left stick movement",
     "Use the left analog stick for the GBA directional buttons.",
     RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {"controls.analog_deadzone", "Controls", "Left stick dead zone (%)",
     "Set the minimum deflection before the stick registers movement.",
     RECOMP_RUNTIME_UI_INT, 0, 95, 5, nullptr, 0, nullptr},
    {"cheats.profile_normal", "Assist & Cheats", "Normal gameplay",
     "Turn the cheat master switch off.",
     RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {"cheats.profile_training", "Assist & Cheats", "Training profile",
     "Enable infinite HP and MP. This replaces the current cheat settings.",
     RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {"cheats.ram_address", "Assist & Cheats", "EWRAM address",
     "Enter a hex address from 02000000 to 0203FFFF.",
     RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, nullptr, 0, nullptr},
    {"cheats.ram_byte", "Assist & Cheats", "EWRAM byte",
     "View the current byte or stage a hex value from 00 to FF.",
     RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, nullptr, 0, nullptr},
    {"cheats.ram_write", "Assist & Cheats", "Write EWRAM byte",
     "Write the staged byte on the next gameplay frame.",
     RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {"display.pause_unfocused", "Display", "Pause when unfocused",
     "Pause gameplay while another window has focus.",
     RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {"audio.mute_unfocused", "Audio", "Mute when unfocused",
     "Silence game audio while another window has focus.",
     RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {aria::core::kSaveTransferPath, "System", "SRAM file path",
     "Enter a local .sav path. Import requires exactly 32 KiB; export needs a new file.",
     RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, nullptr, 0, nullptr},
    {kKeySaveBackup, "System", "Backup SRAM",
     "Create a timestamped backup and SHA-256 manifest for the live and disk saves.",
     RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {aria::core::kSaveImport, "System", "Import SRAM",
     "Back up the active save and replace the live 32 KiB SRAM contents.",
     RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {aria::core::kSaveExport, "System", "Export SRAM",
     "Write current SRAM to the new .sav path.",
     RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {kKeySettingsDefaults, "System", "Restore defaults",
     "Restore AriaRecomp menu and gameplay settings to their defaults.",
     RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {kMenuLanguageKey, "Display", "Menu language",
     "Choose the language for F1 settings.",
     RECOMP_RUNTIME_UI_CHOICE, 0, 1, 1, kLanguages, 2, nullptr},
    {"display.menu_theme", "Display", "Menu theme",
     "Live appearance of F1 settings; saved per profile.",
     RECOMP_RUNTIME_UI_CHOICE, 0, 2, 1, kMenuThemes, 3, nullptr},
    {"dev.location_overlay", "Developer & Stage Select", "Location diagnostics",
     "Read-only display of mode, area, room and current frame; no guest writes.",
     RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {
        kKeyCheatsEnable, "Assist & Cheats", "Enable cheats",
        "Master switch for the cheats below.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyCheatsInfiniteHp, "Assist & Cheats", "Infinite HP",
        "Keeps HP pinned to its current maximum every frame.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyCheatsInfiniteMp, "Assist & Cheats", "Infinite MP",
        "Keeps MP pinned to its current maximum every frame.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyCheatsLevelUpOne, "Assist & Cheats", "Level up (+1)",
        "Gains exactly one level, applying the same stat growth the game "
        "itself would.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyCheatsTargetLevel, "Assist & Cheats", "Target level",
        "Destination level for \"Set level to target\" below.",
        RECOMP_RUNTIME_UI_INT, 1, aria::gameplay::grant_offsets::kMaxLevel, 1,
        nullptr, 0, nullptr,
    },
    {
        kKeyCheatsSetLevel, "Assist & Cheats", "Set level to target",
        "Levels up to the target level above in one step. Never lowers the "
        "current level.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    // Labels and descriptions here are deliberately generic wording of our
    // own -- no in-game item, soul or enemy names appear anywhere in this
    // repository.
    {
        kKeyGrantBulletSouls, "Assist & Cheats", "Grant all bullet souls",
        "Adds one of every red (bullet) soul to the current save.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGrantGuardianSouls, "Assist & Cheats", "Grant all guardian souls",
        "Adds one of every blue (guardian) soul to the current save.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGrantEnchantSouls, "Assist & Cheats", "Grant all enchant souls",
        "Adds one of every yellow (enchant) soul to the current save.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGrantAbilitySouls, "Assist & Cheats", "Grant all ability souls",
        "Adds every traversal ability soul to the current save.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGrantWeapons, "Assist & Cheats", "Grant all weapons",
        "Puts one of every weapon in the inventory.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGrantArmor, "Assist & Cheats", "Grant all armor and accessories",
        "Puts one of every body armor and accessory in the inventory.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGrantConsumables, "Assist & Cheats", "Grant all consumables",
        "Puts one of every consumable item in the inventory.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyRevealMap, "Assist & Cheats", "Reveal full map",
        "Marks every room in the castle as visited on the map screen.",
        RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr,
    },
    // Modern Gameplay & Controls
    {
        kKeyQolQuickLoadouts, "Gameplay & QoL", "Quick loadout presets",
        "Cycle active Soul and Weapon loadout presets on L2/LT or Q without opening pause menu.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyQolFixLuck, "Gameplay & QoL", "Fix Luck stat bug",
        "Experimental Luck adjustment; disabled by default. Requires ROM-backed parity testing.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyQolSoulPity, "Gameplay & QoL", "Soul drop pity system",
        "Experimental soul-drop pity counter; disabled by default.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyQolPityThreshold, "Gameplay & QoL", "Pity kill threshold",
        "Number of consecutive kills without a soul drop before guaranteed drop occurs.",
        RECOMP_RUNTIME_UI_INT, 5, 100, 5, nullptr, 0, nullptr,
    },
    {
        kKeyQolMiniMap, "Gameplay & QoL", "Transparent mini-map",
        "Displays a live transparent castle map overlay in HUD during gameplay.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyQolSoulIndicators, "Gameplay & QoL", "Enemy soul ownership indicators",
        "Displays owned soul count (e.g. 1/9) next to enemy health bars.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyQolFastDoors, "Gameplay & QoL", "Fast room transitions",
        "Bypasses the fade-and-load wait when moving through castle doors for fluid traversal.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyQolFastText, "Gameplay & QoL", "Fast text display",
        "Instantly prints dialogue text without typewriter delays.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyQolCutsceneFf, "Gameplay & QoL", "Cutscene fast-forward",
        "Hold FastForward action or Start to speed through cutscene dialogues.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyDisplayIntegerScaling, "Display", "Integer scaling",
        "Clamps the viewport to whole integer multiples (1x, 2x, 3x, etc.) without fractional shimmer.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyDisplayFilter, "Display", "Physical screen filter",
        "Authentic physical display simulation (LCD subpixel grid, AGS-001, AGS-101, CRT aperture).",
        RECOMP_RUNTIME_UI_CHOICE, 0, 4, 1, kDisplayFilterChoices, 5, nullptr,
    },
    {
        kKeyGraphicsAdaptiveWidescreen, "HD Graphics", "Adaptive widescreen camera",
        "Dynamically extends camera view horizontally to reveal room geometry without stretching.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGraphicsHdBackground, "HD Graphics", "HD atmospheric background",
        "Replaces flat outdoor backdrops and fills widescreen borders with high-definition painted Gothic scenery.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGraphicsHdFonts, "HD Graphics", "HD vectorized typography",
        "Replaces low-resolution 8x8 font tiles with crisp anti-aliased vectorized text.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
    {
        kKeyGraphicsHdDialogue, "HD Graphics", "HD dialogue styling",
        "Experimental dialogue presentation; visual verification is pending.",
        RECOMP_RUNTIME_UI_BOOL, 0, 0, 0, nullptr, 0, nullptr,
    },
};

#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
const auto kItems = [] {
    std::array<RecompRuntimeUiItem,
        std::size(kOtherItems) + std::size(kGpuSettings) + std::size(kGpuPresetActions)> items{};
    auto output = std::copy(std::begin(kOtherItems), std::end(kOtherItems), items.begin());
    for (const auto& preset : kGpuPresetActions) *output++ = preset.row;
    for (const auto& setting : kGpuSettings) *output++ = setting.row;
    return items;
}();
#else
const auto kItems = std::to_array(kOtherItems);
#endif

} // namespace

void SetConfigSavePath(std::string path) {
    ConfigSavePath() = std::move(path);
    saveGameplayBindings = [](const input::GameplayBindings& next, bool customized) {
        auto& config = aria::config::ConfigSystem::Get();
        auto& controls = config.GetConfig().controls;
        const auto previous = controls.gameplayBindings;
        const bool previouslyCustomized = controls.customized;
        controls.gameplayBindings = next;
        controls.customized = customized;
        if (config.SaveToFile(ConfigSavePath())) return true;
        controls.gameplayBindings = previous;
        controls.customized = previouslyCustomized;
        return false;
    };
    PushConfigToSystems();
}

const void* AriaSettingsItems() { return kItems.data(); }
std::size_t AriaSettingsItemCount() { return kItems.size(); }

int AriaUiGet(const char* key, int* valueOut) {
    if (!key || !valueOut) return 0;
    const auto& cfg = aria::config::ConfigSystem::Get().GetConfig();
    if (std::strcmp(key, "controls.analog_dpad") == 0) {
        *valueOut = cfg.controls.analogToDpad;
        return 1;
    }
    if (std::strcmp(key, "controls.analog_deadzone") == 0) {
        *valueOut = static_cast<int>(std::lround(cfg.controls.analogDeadzone * 100));
        return 1;
    }
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    if (const auto* setting = FindGpuSetting(key)) {
        *valueOut = setting->read(cfg.gpuVideo);
        return 1;
    }
#endif
    if (std::strcmp(key, "display.pause_unfocused") == 0) {
        *valueOut = cfg.display.pauseOnUnfocused;
        return 1;
    }
    if (std::strcmp(key, "audio.mute_unfocused") == 0) {
        *valueOut = cfg.audio.muteOnUnfocused;
        return 1;
    }
    if (std::strcmp(key, kMenuLanguageKey) == 0) {
        *valueOut = cfg.display.menuPortuguese;
        return 1;
    }
    if (std::strcmp(key, "display.menu_theme") == 0) {
        *valueOut = cfg.display.menuTheme;
        return 1;
    }
    if (std::strcmp(key, "dev.location_overlay") == 0) {
        *valueOut = cfg.developer.showRoomId;
        return 1;
    }
    const auto& cheats = aria::config::ConfigSystem::Get().GetConfig().cheats;
    if (std::strcmp(key, kKeyCheatsEnable) == 0) {
        *valueOut = cheats.enableCheats ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyCheatsInfiniteHp) == 0) {
        *valueOut = cheats.infiniteHP ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyCheatsInfiniteMp) == 0) {
        *valueOut = cheats.infiniteMP ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyCheatsTargetLevel) == 0) {
        // Clamped on the way out too: a hand-edited aria_config.ini can hold
        // targetLevel = 250, and the row must never display a value outside
        // its own [1, kMaxLevel] range even before the user first touches it.
        int clamped = cheats.targetLevel;
        if (clamped > aria::gameplay::grant_offsets::kMaxLevel) {
            clamped = aria::gameplay::grant_offsets::kMaxLevel;
        }
        if (clamped < 1) clamped = 1;
        *valueOut = clamped;
        return 1;
    }
    const auto& gp = aria::config::ConfigSystem::Get().GetConfig().gameplay;
    if (std::strcmp(key, kKeyQolQuickLoadouts) == 0) {
        *valueOut = gp.enableQuickLoadouts ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyQolFixLuck) == 0) {
        *valueOut = gp.fixLuckStat ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyQolSoulPity) == 0) {
        *valueOut = gp.farmPitySystem ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyQolPityThreshold) == 0) {
        *valueOut = gp.soulPityThreshold;
        return 1;
    }
    if (std::strcmp(key, kKeyQolMiniMap) == 0) {
        *valueOut = gp.transparentMiniMap ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyQolSoulIndicators) == 0) {
        *valueOut = gp.enemySoulIndicators ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyQolFastDoors) == 0) {
        *valueOut = gp.fastDoorTransitions ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyQolFastText) == 0) {
        *valueOut = gp.fastText ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyQolCutsceneFf) == 0) {
        *valueOut = gp.cutsceneFastForward ? 1 : 0;
        return 1;
    }
    const auto& disp = aria::config::ConfigSystem::Get().GetConfig().display;
    const auto& gfx = aria::config::ConfigSystem::Get().GetConfig().graphics;
    if (std::strcmp(key, kKeyDisplayIntegerScaling) == 0) {
        *valueOut = disp.integerScaling ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyDisplayFilter) == 0) {
        *valueOut = static_cast<int>(disp.displayFilter);
        return 1;
    }
    if (std::strcmp(key, kKeyGraphicsAdaptiveWidescreen) == 0) {
        *valueOut = gfx.adaptiveWidescreen ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyGraphicsHdBackground) == 0) {
        *valueOut = gfx.hdBackgrounds ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyGraphicsHdFonts) == 0) {
        *valueOut = gfx.hdFonts ? 1 : 0;
        return 1;
    }
    if (std::strcmp(key, kKeyGraphicsHdDialogue) == 0) {
        *valueOut = gfx.hdDialogueBox ? 1 : 0;
        return 1;
    }
    return 0;
}

int AriaUiSet(const char* key, int value) {
    if (!key) return 0;
    auto& cfg = aria::config::ConfigSystem::Get().GetConfig();
    if (std::strcmp(key, "controls.analog_dpad") == 0) {
        const bool previous = cfg.controls.analogToDpad;
        cfg.controls.analogToDpad = value != 0;
        if (aria::config::ConfigSystem::Get().SaveToFile(ConfigSavePath())) return 1;
        cfg.controls.analogToDpad = previous;
        return 0;
    }
    if (std::strcmp(key, "controls.analog_deadzone") == 0) {
        const float previous = cfg.controls.analogDeadzone;
        cfg.controls.analogDeadzone = std::clamp(value, 0, 95) / 100.0f;
        if (aria::config::ConfigSystem::Get().SaveToFile(ConfigSavePath())) return 1;
        cfg.controls.analogDeadzone = previous;
        return 0;
    }
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    if (const auto* setting = FindGpuSetting(key)) {
        if (value < setting->row.minimum || value > setting->row.maximum) return 0;
        auto next = cfg.gpuVideo;
        setting->write(next, value);
        return SaveGpuSettings(next);
    }
#endif
    if (std::strcmp(key, "display.pause_unfocused") == 0) {
        cfg.display.pauseOnUnfocused = value != 0;
        SaveConfig();
        return 1;
    }
    if (std::strcmp(key, "audio.mute_unfocused") == 0) {
        cfg.audio.muteOnUnfocused = value != 0;
        SaveConfig();
        return 1;
    }
    if (std::strcmp(key, kMenuLanguageKey) == 0) {
        const bool previous = cfg.display.menuPortuguese;
        cfg.display.menuPortuguese = value != 0;
        if (aria::config::ConfigSystem::Get().SaveToFile(ConfigSavePath())) return 1;
        cfg.display.menuPortuguese = previous;
        return 0;
    }
    if (std::strcmp(key, "display.menu_theme") == 0) {
        cfg.display.menuTheme = std::clamp(value, 0, 2);
        SaveConfig();
        return 1;
    }
    if (std::strcmp(key, "dev.location_overlay") == 0) {
        cfg.developer.showRoomId = value != 0;
        SaveConfig();
        return 1;
    }
    auto& cheats = aria::config::ConfigSystem::Get().GetConfig().cheats;
    auto& gp = aria::config::ConfigSystem::Get().GetConfig().gameplay;
    if (std::strcmp(key, kKeyCheatsEnable) == 0) {
        cheats.enableCheats = value != 0;
    } else if (std::strcmp(key, kKeyCheatsInfiniteHp) == 0) {
        cheats.infiniteHP = value != 0;
    } else if (std::strcmp(key, kKeyCheatsInfiniteMp) == 0) {
        cheats.infiniteMP = value != 0;
    } else if (std::strcmp(key, kKeyCheatsTargetLevel) == 0) {
        // Clamped here too (not just the INT row's minimum/maximum, which a
        // host could ignore) so this field can never hold anything the
        // level-up loop would need to re-clamp downstream.
        int clamped = value;
        if (clamped > aria::gameplay::grant_offsets::kMaxLevel) {
            clamped = aria::gameplay::grant_offsets::kMaxLevel;
        }
        if (clamped < 1) clamped = 1;
        cheats.targetLevel = clamped;
    } else if (std::strcmp(key, kKeyQolQuickLoadouts) == 0) {
        gp.enableQuickLoadouts = value != 0;
    } else if (std::strcmp(key, kKeyQolFixLuck) == 0) {
        gp.fixLuckStat = value != 0;
    } else if (std::strcmp(key, kKeyQolSoulPity) == 0) {
        gp.farmPitySystem = value != 0;
    } else if (std::strcmp(key, kKeyQolPityThreshold) == 0) {
        gp.soulPityThreshold = std::clamp(value, 5, 100);
    } else if (std::strcmp(key, kKeyQolMiniMap) == 0) {
        gp.transparentMiniMap = value != 0;
    } else if (std::strcmp(key, kKeyQolSoulIndicators) == 0) {
        gp.enemySoulIndicators = value != 0;
    } else if (std::strcmp(key, kKeyQolFastDoors) == 0) {
        gp.fastDoorTransitions = value != 0;
    } else if (std::strcmp(key, kKeyQolFastText) == 0) {
        gp.fastText = value != 0;
    } else if (std::strcmp(key, kKeyQolCutsceneFf) == 0) {
        gp.cutsceneFastForward = value != 0;
    } else if (std::strcmp(key, kKeyDisplayIntegerScaling) == 0) {
        aria::config::ConfigSystem::Get().GetConfig().display.integerScaling = value != 0;
    } else if (std::strcmp(key, kKeyDisplayFilter) == 0) {
        aria::config::ConfigSystem::Get().GetConfig().display.displayFilter =
            static_cast<aria::config::DisplayFilter>(std::clamp(value, 0, 4));
    } else if (std::strcmp(key, kKeyGraphicsAdaptiveWidescreen) == 0) {
        aria::config::ConfigSystem::Get().GetConfig().graphics.adaptiveWidescreen = value != 0;
    } else if (std::strcmp(key, kKeyGraphicsHdBackground) == 0) {
        aria::config::ConfigSystem::Get().GetConfig().graphics.hdBackgrounds = value != 0;
    } else if (std::strcmp(key, kKeyGraphicsHdFonts) == 0) {
        aria::config::ConfigSystem::Get().GetConfig().graphics.hdFonts = value != 0;
    } else if (std::strcmp(key, kKeyGraphicsHdDialogue) == 0) {
        aria::config::ConfigSystem::Get().GetConfig().graphics.hdDialogueBox = value != 0;
    } else {
        return 0;
    }
    SaveConfig();
    return 1;
}

// The overlay callback runs on the host's event loop while the recompiled
// game is running on its own thread, so nothing here may write guest memory:
// Request only raises a flag, and the per-frame EWRAM hook in main.cpp
// (AriaEwramFrameWrite) applies it at a frame boundary.
int AriaUiAction(const char* key) {
    if (!key) return 0;
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    if (std::strncmp(key, "video.preset.", 13) == 0) {
        for (const auto& preset : kGpuPresetActions) {
            if (std::strcmp(key, preset.row.key) != 0) continue;
            const auto& current = aria::config::ConfigSystem::Get().GetConfig().gpuVideo;
            auto next = graphics::GpuVideoPreset(preset.preset);
            next.backend = current.backend;
            next.sync = current.sync;
            return SaveGpuSettings(next);
        }
        return 0;
    }
#endif
    if (std::strcmp(key, kKeySettingsDefaults) == 0) {
        aria::config::ConfigSystem::Get().ResetToDefaults();
        SaveConfig();
        return 1;
    }
    auto& cheats = aria::config::ConfigSystem::Get().GetConfig().cheats;
    if (std::strcmp(key, "cheats.profile_normal") == 0) {
        cheats.enableCheats = false;
        SaveConfig();
        return 1;
    }
    if (std::strcmp(key, "cheats.profile_training") == 0) {
        cheats = {};
        cheats.enableCheats = cheats.infiniteHP = cheats.infiniteMP = true;
        SaveConfig();
        return 1;
    }
    if (std::strcmp(key, "cheats.ram_write") == 0)
        return cheats.enableCheats && ramEditor.QueueWrite();

    using aria::gameplay::GrantKind;
    struct Entry { const char* key; GrantKind kind; };
    static const Entry kGrants[] = {
        {kKeyGrantBulletSouls,   GrantKind::BulletSouls},
        {kKeyGrantGuardianSouls, GrantKind::GuardianSouls},
        {kKeyGrantEnchantSouls,  GrantKind::EnchantSouls},
        {kKeyGrantAbilitySouls,  GrantKind::AbilitySouls},
        {kKeyGrantWeapons,       GrantKind::Weapons},
        {kKeyGrantArmor,         GrantKind::ArmorAndAccessories},
        {kKeyGrantConsumables,   GrantKind::Consumables},
        {kKeyRevealMap,          GrantKind::RevealMap},
        {kKeyCheatsLevelUpOne,   GrantKind::LevelUpOne},
    };
    // A grant with the master switch off would be a silent no-op (the row is
    // greyed out, but a host that ignores is_enabled could still get here).
    if (!aria::config::ConfigSystem::Get().GetConfig().cheats.enableCheats) {
        return 0;
    }
    // "Set level to target" needs the configured target level alongside the
    // request, unlike every other action row above, so it isn't in the
    // table-driven dispatch.
    if (std::strcmp(key, kKeyCheatsSetLevel) == 0) {
        const int target =
            aria::config::ConfigSystem::Get().GetConfig().cheats.targetLevel;
        aria::gameplay::GrantSystem::Get().RequestSetLevel(target);
        return 1;
    }
    for (const auto& entry : kGrants) {
        if (std::strcmp(key, entry.key) == 0) {
            aria::gameplay::GrantSystem::Get().Request(entry.kind);
            return 1;
        }
    }
    return 0;
}

int AriaUiGetText(const char* key, char* output, std::size_t size) {
    if (!key || !output || !size) return 0;
    if (std::strcmp(key, aria::core::kSaveTransferPath) == 0) {
        const auto& path = SaveTransferPath();
        return std::snprintf(output, size, "%s", path.c_str()) >= 0 &&
               path.size() < size;
    }
    if (std::strcmp(key, "cheats.ram_address") == 0) {
        return std::snprintf(output, size, "%08X", unsigned(ramEditor.Address())) == 8 && size > 8;
    }
    const auto byte = ramEditor.Value();
    if (std::strcmp(key, "cheats.ram_byte") == 0 && byte) {
        return std::snprintf(output, size, "%02X", unsigned(*byte)) == 2 && size > 2;
    }
    return 0;
}

int AriaUiSetText(const char* key, const char* input) {
    if (!key || !input) return 0;
    if (std::strcmp(key, aria::core::kSaveTransferPath) == 0) {
        std::string candidate(input);
        const auto first = candidate.find_first_not_of(" \t\r\n");
        const auto last = candidate.find_last_not_of(" \t\r\n");
        if (first == std::string::npos) return 0;
        candidate = candidate.substr(first, last - first + 1);
        if (candidate.size() >= 120) return 0;
        auto extension = std::filesystem::path(candidate).extension().string();
        std::transform(extension.begin(), extension.end(), extension.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (extension != ".sav") return 0;
        SaveTransferPath() = std::move(candidate);
        return 1;
    }
    if (!aria::config::ConfigSystem::Get().GetConfig().cheats.enableCheats)
        return 0;
    if (std::strcmp(key, "cheats.ram_address") == 0) return ramEditor.SetAddress(input);
    if (std::strcmp(key, "cheats.ram_byte") == 0) return ramEditor.SetValue(input);
    return 0;
}

int AriaUiEnabled(const char* key) {
    if (!key) return 1;
    // Only the keys this catalog owns are ever gated; every other key
    // (the engine's own display.*/graphics.*/assist.* rows) must fall
    // through as enabled -- runtime_ui_enabled() consults this for every
    // key it doesn't recognize itself, so a default of "disabled" here
    // would silently grey out the engine's own settings.
    if (std::strncmp(key, "gameplay.", 9) == 0) {
        if (std::strcmp(key, kKeyQolPityThreshold) == 0) {
            return aria::config::ConfigSystem::Get().GetConfig().gameplay.farmPitySystem ? 1 : 0;
        }
        return 1;
    }
    const bool ownsKey = std::strncmp(key, "cheats.", 7) == 0;
    if (!ownsKey) return 1;
    if (std::strcmp(key, kKeyCheatsEnable) == 0) return 1;
    // Every other cheat row depends on the master switch, so the dependency
    // is visible rather than a silent no-op when it's off. Listed key by key
    // instead of "any cheats.* key": an unowned cheats.* key still falls
    // through to the fail-closed 0 below, so a row can never look live
    // without something behind it.
    const bool cheatsOn =
        aria::config::ConfigSystem::Get().GetConfig().cheats.enableCheats;
    if (std::strcmp(key, "cheats.profile_normal") == 0 ||
        std::strcmp(key, "cheats.profile_training") == 0) return 1;
    if (std::strcmp(key, "cheats.ram_write") == 0)
        return cheatsOn && ramEditor.CanWrite();
    if (std::strcmp(key, "cheats.ram_byte") == 0)
        return cheatsOn && ramEditor.Value().has_value();
    static const char* const kGatedKeys[] = {
        "cheats.ram_address",
        kKeyCheatsInfiniteHp,   kKeyCheatsInfiniteMp,
        kKeyGrantBulletSouls,   kKeyGrantGuardianSouls,
        kKeyGrantEnchantSouls,  kKeyGrantAbilitySouls,
        kKeyGrantWeapons,       kKeyGrantArmor,
        kKeyGrantConsumables,   kKeyRevealMap,
        kKeyCheatsLevelUpOne,   kKeyCheatsTargetLevel,
        kKeyCheatsSetLevel,
    };
    for (const char* gated : kGatedKeys) {
        if (std::strcmp(key, gated) == 0) return cheatsOn ? 1 : 0;
    }
    return 0;
}

} // namespace aria::ui
