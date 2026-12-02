#pragma once

#include "imgui.h"
#include "ui/menu_input_family.hpp"

namespace aria::ui {

inline void DrawMenuGlyph(MenuInputFamily family, bool accept) {
    const float height = ImGui::GetTextLineHeight();
    const bool keyboard = family == MenuInputFamily::Keyboard;
    const char* label = accept ? "Enter" : "Esc";
    float width = keyboard ? ImGui::CalcTextSize(label).x + 8.0f : height;
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const ImVec2 center(origin.x + width * 0.5f, origin.y + height * 0.5f);
    auto* draw = ImGui::GetWindowDrawList();
    const auto color = ImGui::GetColorU32(ImGuiCol_Text);
    if (keyboard) {
        draw->AddRect(origin, ImVec2(origin.x + width, origin.y + height), color, 3.0f);
    } else {
        draw->AddCircle(center, height * 0.46f, color);
        if (family == MenuInputFamily::PlayStation) {
            const float radius = height * 0.2f;
            if (accept) {
                draw->AddLine(ImVec2(center.x - radius, center.y - radius),
                              ImVec2(center.x + radius, center.y + radius), color, 1.5f);
                draw->AddLine(ImVec2(center.x + radius, center.y - radius),
                              ImVec2(center.x - radius, center.y + radius), color, 1.5f);
            } else {
                draw->AddCircle(center, radius, color, 0, 1.5f);
            }
            ImGui::Dummy(ImVec2(width, height));
            return;
        }
        const bool swapped = family == MenuInputFamily::Nintendo;
        label = accept != swapped ? "A" : "B";
    }
    draw->AddText(ImVec2(center.x - ImGui::CalcTextSize(label).x * 0.5f, origin.y),
                  color, label);
    ImGui::Dummy(ImVec2(width, height));
}

} // namespace aria::ui
