#pragma once

#include <algorithm>
#include "imgui.h"
#include "ui/menu_input_family.hpp"

namespace aria::ui {

enum class GlyphShape { Key, Button, Cross, Circle };

inline void DrawInputGlyph(GlyphShape shape, const char* label = "") {
    const float height = ImGui::GetTextLineHeight();
    const float textWidth = ImGui::CalcTextSize(label).x;
    const float width = std::max(height, textWidth + 8.0f);
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const ImVec2 center(origin.x + width * 0.5f, origin.y + height * 0.5f);
    auto* draw = ImGui::GetWindowDrawList();
    const auto color = ImGui::GetColorU32(ImGuiCol_Text);
    draw->AddRect(origin, ImVec2(origin.x + width, origin.y + height), color,
                  shape == GlyphShape::Key ? 3.0f : height * 0.5f);
    const float radius = height * 0.2f;
    if (shape == GlyphShape::Cross) {
        draw->AddLine(ImVec2(center.x - radius, center.y - radius),
                      ImVec2(center.x + radius, center.y + radius), color, 1.5f);
        draw->AddLine(ImVec2(center.x + radius, center.y - radius),
                      ImVec2(center.x - radius, center.y + radius), color, 1.5f);
    } else if (shape == GlyphShape::Circle) {
        draw->AddCircle(center, radius, color, 0, 1.5f);
    } else {
        draw->AddText(ImVec2(center.x - textWidth * 0.5f, origin.y), color, label);
    }
    ImGui::Dummy(ImVec2(width, height));
}

inline void DrawMenuGlyph(MenuInputFamily family, bool accept) {
    if (family == MenuInputFamily::Keyboard) {
        DrawInputGlyph(GlyphShape::Key, accept ? "Enter" : "Esc");
    } else if (family == MenuInputFamily::PlayStation) {
        DrawInputGlyph(accept ? GlyphShape::Cross : GlyphShape::Circle);
    } else {
        const bool swap = family == MenuInputFamily::Nintendo && !nintendoPadUsesLabels;
        DrawInputGlyph(GlyphShape::Button, accept != swap ? "A" : "B");
    }
}

inline void DrawGameplayPadGlyph(MenuInputFamily family, size_t bit);

inline void DrawMenuFooter(MenuInputFamily family, bool portuguese = false) {
    const auto label = [portuguese](const char* english, const char* pt) {
        ImGui::SameLine();
        ImGui::TextDisabled("%s", portuguese ? pt : english);
    };
    if (family == MenuInputFamily::Keyboard) {
        DrawInputGlyph(GlyphShape::Key, "F1");
        ImGui::SameLine();
        ImGui::TextDisabled("/");
        ImGui::SameLine();
        DrawInputGlyph(GlyphShape::Key, "Esc");
        label("Close", "Fechar");
        ImGui::SameLine(0.0f, 14.0f);
        ImGui::TextDisabled("%s", portuguese ? "D-pad / Setas  Navegar" : "D-pad / Arrows  Navigate");
        ImGui::SameLine(0.0f, 14.0f);
        DrawInputGlyph(GlyphShape::Key, "F12");
        label("Screenshot", "Captura");
        return;
    }

    DrawMenuGlyph(family, true);
    label("Select", "Selecionar");
    ImGui::SameLine(0.0f, 14.0f);
    DrawMenuGlyph(family, false);
    label("Back", "Voltar");
    ImGui::SameLine(0.0f, 14.0f);
    DrawGameplayPadGlyph(family, 9);
    ImGui::SameLine(0.0f, 3.0f);
    ImGui::TextDisabled("/");
    ImGui::SameLine(0.0f, 3.0f);
    DrawGameplayPadGlyph(family, 8);
    label("Tabs", "Abas");
    ImGui::SameLine(0.0f, 14.0f);
    DrawGameplayPadGlyph(family, 3);
    label("Close", "Fechar");
}

inline void DrawGameplayPadGlyph(MenuInputFamily family, size_t bit) {
    constexpr std::array xbox{"A", "B", "View", "Menu", ">", "<", "^", "v", "RB", "LB"};
    constexpr std::array nintendo{"A", "B", "-", "+", ">", "<", "^", "v", "R", "L"};
    constexpr std::array playstation{"", "", "Share", "Options", ">", "<", "^", "v", "R1", "L1"};
    if (family == MenuInputFamily::PlayStation && bit < 2) {
        DrawInputGlyph(bit == 0 ? GlyphShape::Cross : GlyphShape::Circle);
    } else {
        const auto& labels = family == MenuInputFamily::Nintendo ? nintendo :
            family == MenuInputFamily::PlayStation ? playstation : xbox;
        const bool swap = family == MenuInputFamily::Nintendo && !nintendoPadUsesLabels && bit < 2;
        DrawInputGlyph(GlyphShape::Button, labels[swap ? 1 - bit : bit]);
    }
}

} // namespace aria::ui
