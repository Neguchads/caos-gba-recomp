#include "recomp_runtime_ui.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "ui/native_theme.hpp"
#include "ui/gameplay_control_capture.hpp"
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
void render(float width, float height) {
    static const RecompRuntimeUiItem items[] = {
        {"test.toggle", "Gameplay & QoL", "Quick loadout presets",
         "A longer description that must fit the card at small desktop sizes.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr},
        {"test.count", "Gameplay & QoL", "Pity threshold",
         "The number of dry kills before the optional feature takes effect.",
         RECOMP_RUNTIME_UI_INT, 0, 10, 1, nullptr, 0, nullptr},
        {"controls.analog_dpad", "Controls", "Left stick movement",
         "Controls smoke fixture.",
         RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, nullptr, 0, nullptr}
    };
    int value = 0;
    RecompRuntimeUiConfig cfg{};
    cfg.title = "Aria of Sorrow";
    cfg.subtitle = "Game Boy Advance runtime settings";
    cfg.theme = "gba";
    cfg.items = items;
    cfg.item_count = sizeof(items) / sizeof(items[0]);
    cfg.callbacks.context = &value;
    cfg.callbacks.get_value = read;
    cfg.callbacks.set_value = write;
    auto* ui = recomp_runtime_ui_create(&cfg);
    assert(ui);
    recomp_runtime_ui_open(ui);
    assert(recomp_runtime_ui_is_open(ui));
    // Enter the first section so the compact layout renders actual cards.
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0);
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
    for (int i = 0; i < 2; ++i) {
        ImGui::NewFrame();
        recomp_runtime_ui_render_imgui(ui);
        auto* window = ImGui::FindWindowByName("##recomp-runtime-ui");
        assert(window && window->Size.x > 0 && window->Size.y > 0);
        assert(window->Size.x <= width && window->Size.y <= height);
        ImGui::Render();
        assert(ImGui::GetDrawData()->CmdListsCount > 0);
    }
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_BACK, 1, 0);
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_DOWN, 1, 0);
    recomp_runtime_ui_handle_input(ui, RECOMP_RUNTIME_UI_INPUT_ACCEPT, 1, 0);
    aria::ui::controlCapture = aria::ui::BindingCell{aria::input::BindingDevice::Mouse, 0, 1};
    for (int i = 0; i < 2; ++i) {
        ImGui::NewFrame();
        recomp_runtime_ui_render_imgui(ui);
        ImGui::Render();
    }
    const auto& target = aria::ui::mouseCaptureTarget;
    assert(target.Contains((target.left + target.right) / 2, (target.top + target.bottom) / 2));
    aria::ui::controlCapture.reset();
    ImGui::NewFrame();
    recomp_runtime_ui_render_imgui(ui);
    ImGui::Render();
    assert(!target.Contains(0, 0));
    recomp_runtime_ui_close(ui);
    assert(!recomp_runtime_ui_is_open(ui));
    ImGui::DestroyContext();
    recomp_runtime_ui_destroy(ui);
    std::printf("Native menu layout smoke: %.0fx%.0f\n", width, height);
}
}
int main() {
    auto theme = launcher_theme_gba();
    aria::ui::ApplyNativeMenuTheme(theme);
    assert(theme.radius_sm == 8 && theme.row_height == 48 && theme.accent2.r > theme.accent2.b);
    aria::ui::ApplyNativeMenuTheme(theme, 1);
    assert(theme.accent2.b > theme.accent2.r && theme.radius_sm == 4);
    aria::ui::ApplyNativeMenuTheme(theme, 2);
    assert(theme.text.r == 1 && theme.background.r < .02f);
    render(480, 320);
    render(640, 480);
    render(960, 640);
    render(1920, 1080);
}
