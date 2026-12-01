#pragma once
#include "imgui.h"
namespace aria::ui {
// Scoped native visual tokens. Do not leak styling into the game HUD or
// replace the runtime's existing input, navigation or setting callbacks.
class NativeMenuTheme {
public:
    NativeMenuTheme() {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 5.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 8));
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(.055f,.06f,.085f,.97f));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(.085f,.09f,.12f,1));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(.14f,.15f,.20f,1));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(.31f,.13f,.21f,1));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(.52f,.20f,.31f,1));
        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(.31f,.13f,.21f,1));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(.52f,.20f,.31f,1));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(.86f,.70f,.40f,1));
    }
    ~NativeMenuTheme() { ImGui::PopStyleColor(8); ImGui::PopStyleVar(5); }
    NativeMenuTheme(const NativeMenuTheme&) = delete;
    NativeMenuTheme& operator=(const NativeMenuTheme&) = delete;
};
}
