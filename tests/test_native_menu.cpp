#include "recomp_runtime_ui_internal.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "ui/native_theme.hpp"
#include "ui/aria_i18n.hpp"
#include "ui/menu_input_family.hpp"
#include <string_view>
#include <cassert>
#include <cstdio>

namespace {
int read(void* context, const RecompRuntimeUiItem*, int* out) {
    *out = *static_cast<int*>(context);
    return 1;
}
int write(void* context, const RecompRuntimeUiItem*, int value) {
    *static_cast<int*>(context) = value;
    return 1;
}
void render(float width, float height, aria::ui::MenuInputFamily padFamily) {
    static const RecompRuntimeUiItem items[] = {
        {"system.state_slot", "Assist Tools", "State slot",
         "State slot fixture", RECOMP_RUNTIME_UI_INT, 1, 10, 1, nullptr, 0, nullptr},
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
         RECOMP_RUNTIME_UI_INT, 0, 10, 1, nullptr, 0, nullptr}
    };
    int value = 9;
    RecompRuntimeUiConfig cfg{};
    cfg.title = "Aria of Sorrow";
    cfg.subtitle = "Game Boy Advance runtime settings";
    cfg.theme = "gba";
    cfg.callbacks.context = &value;
    cfg.callbacks.get_value = read;
    cfg.callbacks.set_value = write;
    RecompRuntimeUiStandardConfig standard{};
    standard.menu = cfg;
    standard.features = RECOMP_RUNTIME_UI_STANDARD_RESUME;
    standard.extra_items = items;
    standard.extra_item_count = sizeof(items) / sizeof(items[0]);
    auto* ui = recomp_runtime_ui_create_standard(&standard);
    assert(ui);
    assert(ui->section_count == 8);
    assert(std::string_view(ui->sections[0]) == "Home");
    assert(std::string_view(ui->sections[7]) == "Performance & Dev");
    assert(recomp_runtime_ui_section_item_count(ui, 6) == 2);
    assert(recomp_runtime_ui_section_item_count(ui, 5) == 0);
    recomp_runtime_ui_open(ui);
    assert(recomp_runtime_ui_is_open(ui));
    assert(recomp_runtime_ui_section_item_count(ui, 0) == 7);
    recomp_runtime_ui_enter_section(ui, 0);
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_DOWN, 1, 0);
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0);
    assert(value == 10);
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_RIGHT, 1, 0);
    assert(value == 10);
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
            ui->row_index = 2;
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
        recomp_runtime_ui_enter_section(ui, 0);
        const auto draw_cards = [&] {
            ImGui::NewFrame();
            recomp_runtime_ui_render_imgui(ui);
            auto* parent = ImGui::FindWindowByName("##recomp-runtime-ui");
            assert(parent && parent->DC.ChildWindows.Size == 1);
            auto* cards = parent->DC.ChildWindows[0];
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
        assert(ui->row_index == 6);
        assert(cards->Scroll.y > scroll_before_navigation);
    }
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
