#include "recomp_runtime_ui_internal.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "ui/native_theme.hpp"
#include "ui/aria_i18n.hpp"
#include "ui/menu_input_family.hpp"
#include "ui/menu_home.hpp"
#include "ui/focus_settings.hpp"
#include <string_view>
#include "ui/gameplay_control_capture.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>

namespace {
static const char* const kLanguages[] = {"English", "Português (Brasil)"};
struct FixtureState {
    int value = 9;
    int state_mask = 9;
    int language = 0;
    int pause = 0;
    int mute = 0;
    int actions = 0;
};
int read(void* context, const RecompRuntimeUiItem* item, int* out) {
    auto& state = *static_cast<FixtureState*>(context);
    if (item && item->key && std::strcmp(item->key, "display.menu_language") == 0)
        *out = state.language;
    else if (item && item->key && std::strcmp(item->key, "display.pause_unfocused") == 0)
        *out = state.pause;
    else if (item && item->key && std::strcmp(item->key, "audio.mute_unfocused") == 0)
        *out = state.mute;
    else if (item && item->key && std::strcmp(item->key, "system.state_slot_mask") == 0)
        *out = state.state_mask;
    else
        *out = state.value;
    return 1;
}
int write(void* context, const RecompRuntimeUiItem* item, int value) {
    auto& state = *static_cast<FixtureState*>(context);
    if (item && item->key && std::strcmp(item->key, "display.menu_language") == 0)
        state.language = value;
    else if (item && item->key && std::strcmp(item->key, "display.pause_unfocused") == 0)
        state.pause = value;
    else if (item && item->key && std::strcmp(item->key, "audio.mute_unfocused") == 0)
        state.mute = value;
    else
        state.value = value;
    return 1;
}
int action(void* context, const RecompRuntimeUiItem*) {
    ++static_cast<FixtureState*>(context)->actions;
    return 1;
}
int enabled(void* context, const RecompRuntimeUiItem* item) {
    const auto& state = *static_cast<FixtureState*>(context);
    if (item && item->key &&
        std::strcmp(item->key, RECOMP_RUNTIME_UI_KEY_LOAD_STATE) == 0)
        return state.value >= 1 && state.value <= 10 &&
            (state.state_mask & (1 << (state.value - 1))) != 0;
    return 1;
}
void render(float width, float height, aria::ui::MenuInputFamily padFamily) {
    static const RecompRuntimeUiItem items[] = {
        {"system.state_slot", "Assist Tools", "State slot",
         "State slot fixture", RECOMP_RUNTIME_UI_INT, 1, 10, 1, nullptr, 0, nullptr},
        {"display.menu_language", "Display", "Menu language",
         "Choose the language for F1 settings.", RECOMP_RUNTIME_UI_CHOICE,
         0, 1, 1, kLanguages, 2, nullptr},
        {"display.pause_unfocused", "Display", "Pause when unfocused",
         "Pause gameplay while another window has focus.", RECOMP_RUNTIME_UI_BOOL,
         0, 1, 1, nullptr, 0, nullptr},
        {"audio.mute_unfocused", "Audio", "Mute when unfocused",
         "Silence game audio while another window has focus.", RECOMP_RUNTIME_UI_BOOL,
         0, 1, 1, nullptr, 0, nullptr},
        {"aria.sram.path", "System", "SRAM file path",
         "Enter the path of a 32 KiB .sav. Export needs a new file.",
         RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, nullptr, 0, nullptr},
        {"test.extra1", "System", "First extra card",
         "Extra settings to force the Home list to scroll.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra2", "System", "Second extra card",
         "Extra settings to force the Home list to scroll.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra3", "System", "Third extra card",
         "Extra settings to force the Home list to scroll.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra4", "System", "Last extra card",
         "Extra settings to force the Home list to scroll.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.toggle", "Gameplay & QoL", "Quick loadout presets",
         "A longer description that must fit the card at small desktop sizes.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.count", "Gameplay & QoL", "Pity threshold",
         "The number of dry kills before the optional feature takes effect.",
         RECOMP_RUNTIME_UI_INT, 0, 10, 1, nullptr, 0, nullptr},
        {"test.extra5", "Gameplay & QoL", "Extra setting five",
         "An additional scroll fixture row.", RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra6", "Gameplay & QoL", "Extra setting six",
         "An additional scroll fixture row.", RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra7", "Gameplay & QoL", "Extra setting seven",
         "An additional scroll fixture row.", RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra8", "Gameplay & QoL", "Extra setting eight",
         "An additional scroll fixture row.", RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra9", "Gameplay & QoL", "Extra setting nine",
         "An additional scroll fixture row.", RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.extra10", "Gameplay & QoL", "Extra setting ten",
         "An additional scroll fixture row.", RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"controls.analog_dpad", "Controls", "Left stick movement",
         "Controls smoke fixture.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr}
    };
    FixtureState state;
    RecompRuntimeUiConfig cfg{};
    cfg.title = "Aria of Sorrow";
    cfg.subtitle = "Game Boy Advance runtime settings";
    cfg.theme = "gba";
    cfg.callbacks.context = &state;
    cfg.callbacks.get_value = read;
    cfg.callbacks.set_value = write;
    cfg.callbacks.run_action = action;
    cfg.callbacks.is_enabled = enabled;
    RecompRuntimeUiStandardConfig standard{};
    standard.menu = cfg;
    standard.features = RECOMP_RUNTIME_UI_STANDARD_RESUME |
        RECOMP_RUNTIME_UI_STANDARD_SAVE_STATE |
        RECOMP_RUNTIME_UI_STANDARD_LOAD_STATE;
    standard.extra_items = items;
    standard.extra_item_count = sizeof(items) / sizeof(items[0]);
    aria::ui::home_detail::homeNavigationUi = nullptr;
    auto* ui = recomp_runtime_ui_create_standard(&standard);
    assert(ui);
    const auto* load_item = aria::ui::home_detail::find_item(
        ui, RECOMP_RUNTIME_UI_KEY_LOAD_STATE);
    assert(load_item);
    assert(!recomp_runtime_ui_item_enabled(ui, load_item));
    assert(aria::ui::home_detail::home_slot_action_enabled(
        ui, load_item, aria::ui::home_detail::state_slot_exists(state.state_mask, 4)));
    assert(!aria::ui::home_detail::home_slot_action_enabled(
        ui, load_item, aria::ui::home_detail::state_slot_exists(state.state_mask, 2)));
    assert(ui->section_count == 8);
    assert(std::string_view(ui->sections[0]) == "Home");
    assert(std::string_view(ui->sections[7]) == "Performance & Dev");
    assert(recomp_runtime_ui_section_item_count(ui, 6) == 8);
    assert(recomp_runtime_ui_section_item_count(ui, 5) == 0);
    recomp_runtime_ui_open(ui);
    assert(recomp_runtime_ui_is_open(ui));
    assert(recomp_runtime_ui_section_item_count(ui, 0) == 10);
    size_t save_path_row = 0;
    for (size_t row = 0; row < recomp_runtime_ui_section_item_count(ui, 0); ++row) {
        const auto* item = recomp_runtime_ui_section_item(ui, 0, row);
        if (item && item->key && std::strcmp(item->key, "aria.sram.path") == 0) {
            save_path_row = row;
            break;
        }
    }
    recomp_runtime_ui_enter_section(ui, 0);
    ui->row_index = save_path_row;
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0);
    assert(ui->editing_text);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = ImVec2(width, height);
    io.DeltaTime = 1.0f / 60.0f;
    unsigned char* pixels = nullptr;
    int w = 0, h = 0;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &w, &h);
    assert(pixels && w > 0 && h > 0);
    constexpr aria::ui::MenuInputFamily families[] = {
        aria::ui::MenuInputFamily::Keyboard, aria::ui::MenuInputFamily::Xbox,
        aria::ui::MenuInputFamily::PlayStation, aria::ui::MenuInputFamily::Nintendo,
    };
    for (size_t tab = 0; tab < ui->section_count; ++tab) {
        recomp_runtime_ui_enter_section(ui, tab);
        if (tab == 0) {
            ui->row_index = save_path_row;
            recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0);
            assert(ui->editing_text);
        } else {
            ui->editing_text = 0;
        }
        aria::ui::menuInputFamily = families[tab % 4];
        aria::ui::gameplayPadFamily = padFamily;
        aria::ui::gameplayKeyNames[0] = "Space";
        ImGui::NewFrame();
        recomp_runtime_ui_render_imgui(ui);
        auto* window = ImGui::FindWindowByName("##recomp-runtime-ui");
        assert(window && window->Size.x > 0 && window->Size.y > 0);
        assert(window->Size.x <= width && window->Size.y <= height);
        ImGui::Render();
        assert(ImGui::GetDrawData()->CmdListsCount > 0);
    }
    if (height == 320) {
        recomp_runtime_ui_enter_section(ui, 6);
        const auto draw_cards = [&] {
            ImGui::NewFrame();
            recomp_runtime_ui_render_imgui(ui);
            auto* parent = ImGui::FindWindowByName("##recomp-runtime-ui");
            assert(parent && parent->DC.ChildWindows.Size >= 1);
            ImGuiWindow* cards = nullptr;
            float max_scroll = 0.0f;
            for (int i = 0; i < parent->DC.ChildWindows.Size; ++i) {
                auto* child = parent->DC.ChildWindows[i];
                if (child->ScrollMax.y > max_scroll) {
                    max_scroll = child->ScrollMax.y;
                    cards = child;
                }
            }
            assert(cards);
            ImGui::Render();
            return cards;
        };
        const auto* cards = draw_cards();
        cards = draw_cards();
        const float scroll_before_navigation = cards->Scroll.y;

        io.AddMousePosEvent(cards->Pos.x + 25, cards->Pos.y + 27);
        draw_cards();
        // Up wraps to the offscreen last card while the pointer stays over
        // the first card. The model selection must win and scroll into view.
        recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_UP, 1, 0);
        draw_cards();
        cards = draw_cards();
        assert(ui->row_index == 7);
        assert(cards->Scroll.y > scroll_before_navigation);
    }
    recomp_runtime_ui_enter_section(ui, 0);
    using aria::ui::HandleDawnHomeInput;
    using aria::ui::home_detail::HomeFocusIndex;
    assert(HomeFocusIndex(ui) == aria::ui::home_detail::kHomeLanguageFocus);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(state.language == 1);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HomeFocusIndex(ui) == aria::ui::home_detail::kHomePauseFocus);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(state.pause == 1);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HomeFocusIndex(ui) == aria::ui::home_detail::kHomeMuteFocus);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(state.mute == 1);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HomeFocusIndex(ui) == aria::ui::home_detail::kHomeSlotFocusStart);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(state.value == 1);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(state.actions == 1);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(state.actions == 2);
    for (int i = 0; i < 32; ++i)
        assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HomeFocusIndex(ui) == aria::ui::home_detail::kHomeScreenshotFocus);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(aria::ui::ConsumeScreenshotRequest());
    assert(!aria::ui::ConsumeScreenshotRequest());
    assert(aria::ui::home_detail::homeExtraSlotsExpanded);
    assert(aria::ui::home_detail::state_slot_exists(1 << 3, 4));
    assert(!aria::ui::home_detail::state_slot_exists(1 << 3, 2));
    assert(!aria::ui::home_detail::state_slot_exists(1 << 10, 11));
    state.value = 2; // Current slot is empty; slot 4 has a state file.
    for (int i = 0; i < 18; ++i)
        assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HomeFocusIndex(ui) == aria::ui::home_detail::kHomeSlotFocusStart + 11);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(state.value == 4 && state.actions == 3);
    for (int i = 0; i < 26; ++i)
        assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0));
    assert(HomeFocusIndex(ui) == aria::ui::home_detail::kHomeQuitFocus);
    assert(HandleDawnHomeInput(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0));
    assert(aria::ui::ConsumeRuntimeQuitRequest());
    assert(!aria::ui::ConsumeRuntimeQuitRequest());
    size_t controls_section = 0;
    while (controls_section < ui->section_count &&
           std::string_view(ui->sections[controls_section]) != "Controls") ++controls_section;
    assert(controls_section < ui->section_count);
    recomp_runtime_ui_enter_section(ui, controls_section);
    aria::ui::controlCapture = aria::ui::BindingCell{aria::input::BindingDevice::Mouse, 0, 1};
    for (int i = 0; i < 2; ++i) {
        ImGui::NewFrame();
        recomp_runtime_ui_render_imgui(ui);
        ImGui::Render();
    }
    const auto& target = aria::ui::mouseCaptureTarget;
    assert(target.left < target.right && target.top < target.bottom);
    assert(target.left >= 0 && target.top >= 0 && target.right <= width && target.bottom <= height);
    aria::ui::controlCapture.reset();
    ImGui::NewFrame();
    recomp_runtime_ui_render_imgui(ui);
    ImGui::Render();
    assert(target.left == target.right && target.top == target.bottom);
    recomp_runtime_ui_close(ui);
    assert(!recomp_runtime_ui_is_open(ui));
    ImGui::DestroyContext();
    recomp_runtime_ui_destroy(ui);
    std::printf("Native menu layout smoke: %.0fx%.0f\n", width, height);
}
}
int main() {
    using aria::ui::MenuText;
    assert(std::string_view(MenuText(false, "Resume")) == "Resume");
    assert(std::string_view(MenuText(true, "Resume")) == "Retomar");
    assert(std::string_view(MenuText(true, "Show FPS")) == "Exibir FPS");
    assert(std::string_view(MenuText(true, "Jump")) == "Pular");
    assert(std::string_view(MenuText(true, "Session & Language")) == "Sessão e idioma");
    assert(std::string_view(MenuText(true, "Texture filtering")) == "Filtragem de textura");
    assert(std::string_view(MenuText(true, "Nearest")) == "Mais próximo");
    assert(std::string_view(MenuText(true, "Bicubic")) == "Bicúbico");
    assert(std::string_view(aria::ui::MenuStatusText(true,
        "SRAM import failed: Expected an SRAM file of 32 KiB.")) ==
        "Falha ao importar a SRAM: O arquivo SRAM precisa ter 32 KiB.");
    assert(std::string_view(MenuText(true, "Unknown")) == "Unknown");
    assert(MenuText(true, nullptr) == nullptr);
    auto theme = launcher_theme_gba();
    aria::ui::ApplyNativeMenuTheme(theme);
    assert(theme.radius_sm == 8 && theme.radius_lg == 10 && theme.row_height == 48);
    assert(theme.accent2.b > theme.accent2.r && theme.accent.r > theme.accent.g);
    aria::ui::ApplyNativeMenuTheme(theme, 1);
    assert(theme.accent2.b > theme.accent2.r && theme.radius_sm == 4);
    aria::ui::ApplyNativeMenuTheme(theme, 2);
    assert(theme.text.r == 1 && theme.background.r < .02f);
    using aria::ui::MenuInputFamily;
    render(480, 320, MenuInputFamily::Xbox);
    render(640, 480, MenuInputFamily::PlayStation);
    render(960, 640, MenuInputFamily::Nintendo);
    render(1920, 1080, MenuInputFamily::Xbox);
}
