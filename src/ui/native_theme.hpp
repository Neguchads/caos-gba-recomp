#pragma once
#include "launcher_theme.h"
#include "imgui.h"
#include <filesystem>
#include <system_error>
namespace aria::ui {
inline ImFont* dawnMenuBodyFont = nullptr;
inline ImFont* dawnMenuHeadingFont = nullptr;

inline void LoadDawnMenuFonts(ImGuiIO& io) {
    static constexpr ImWchar latinExtendedRanges[] = {
        0x0020, 0x024F,
        0x2010, 0x2027,
        0,
    };
    static constexpr const char* candidates[] = {
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/system/fonts/Roboto-Regular.ttf",
    };
    std::error_code ec;
    for (const char* path : candidates) {
        ec.clear();
        if (!std::filesystem::exists(path, ec) || ec) continue;
        auto* body = io.Fonts->AddFontFromFileTTF(path, 17.0f, nullptr, latinExtendedRanges);
        auto* heading = io.Fonts->AddFontFromFileTTF(path, 22.0f, nullptr, latinExtendedRanges);
        if (body) {
            dawnMenuBodyFont = body;
            dawnMenuHeadingFont = heading ? heading : body;
            io.FontDefault = body;
            return;
        }
    }
    dawnMenuBodyFont = io.Fonts->AddFontDefault();
    dawnMenuHeadingFont = dawnMenuBodyFont;
    io.FontDefault = dawnMenuBodyFont;
}

// Match the CDOS F1 palette in the host runtime menu.
inline void ApplyNativeMenuTheme(LauncherTheme& t, int variant = 0) {
    t.background = lng_rgba(.055f,.071f,.098f,.90f);
    t.background2 = lng_rgba(.075f,.095f,.135f,.97f);
    t.panel = lng_rgba(.086f,.110f,.153f,.92f);
    t.panel_hovered = lng_rgba(.22f,.74f,.97f,.44f);
    t.control = lng_rgba(.13f,.17f,.23f,.95f);
    t.control_hovered = lng_rgba(.18f,.24f,.34f,1);
    t.border = lng_rgba(.20f,.30f,.42f,.60f);
    t.accent = lng_rgba(.86f,.20f,.28f,1);
    t.accent_dim = lng_rgba(.88f,.21f,.29f,1);
    t.accent2 = lng_rgba(.22f,.74f,.97f,1);
    t.text = lng_rgba(.93f,.95f,.98f,1);
    t.text_muted = lng_rgba(.55f,.61f,.70f,1);
    t.focus_ring = lng_rgba(.22f,.74f,.97f,1);
    t.radius_sm = 8;
    t.radius_lg = 10;
    t.spacing_sm = 8;
    t.spacing_md = 12;
    t.spacing_lg = 14;
    t.row_height = 48;
    t.scanlines = 0;
    if (variant == 1) {
        // Original blue/cyan palette, inspired by Dread's technical visual hierarchy.
        t.background = lng_rgba(.025f,.055f,.095f,1);
        t.background2 = lng_rgba(.045f,.09f,.15f,1);
        t.panel = lng_rgba(.045f,.085f,.14f,1);
        t.panel_hovered = lng_rgba(.09f,.19f,.27f,1);
        t.control = lng_rgba(.075f,.13f,.20f,1);
        t.control_hovered = lng_rgba(.12f,.23f,.33f,1);
        t.border = lng_rgba(.20f,.36f,.46f,1);
        t.accent = lng_rgba(.08f,.57f,.75f,1);
        t.accent_dim = lng_rgba(.05f,.31f,.43f,1);
        t.accent2 = lng_rgba(.40f,.91f,.98f,1);
        t.text = lng_rgba(.95f,.94f,.97f,1);
        t.text_muted = lng_rgba(.70f,.71f,.77f,1);
        t.focus_ring = t.accent2;
        t.radius_sm = 4;
        t.radius_lg = 8;
        t.spacing_lg = 18;
    } else if (variant == 2) {
        t.background = lng_rgba(.015f,.015f,.015f,1);
        t.background2 = t.background;
        t.panel = t.background;
        t.panel_hovered = lng_rgba(.20f,.20f,.20f,1);
        t.control = lng_rgba(.08f,.08f,.08f,1);
        t.control_hovered = t.panel_hovered;
        t.border = lng_rgba(.70f,.70f,.70f,1);
        t.text = lng_rgba(1,1,1,1);
        t.text_muted = lng_rgba(.87f,.87f,.87f,1);
        t.accent = lng_rgba(.80f,.60f,.10f,1);
        t.accent_dim = lng_rgba(.40f,.30f,.05f,1);
        t.accent2 = lng_rgba(1,.90f,.20f,1);
        t.focus_ring = t.accent2;
        t.radius_lg = 14;
        t.spacing_lg = 18;
    }
}

inline bool PushDawnOfSorrowMenuStyle(int variant, const LauncherTheme& theme) {
    if (variant != 0) return false;

    const float scale = theme.spacing_lg / 14.0f;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
                        ImVec2(theme.spacing_lg, theme.spacing_lg * 12.0f / 14.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f * scale, 6.0f * scale));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,
                        ImVec2(theme.spacing_sm * 1.25f, theme.spacing_sm));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, theme.radius_lg);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, theme.radius_sm);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, theme.radius_sm * 0.625f);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, theme.radius_sm * 0.625f);
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, theme.radius_sm * 0.75f);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, theme.radius_sm * 0.75f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);

    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(.93f,.95f,.98f,1));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImVec4(.55f,.61f,.70f,1));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(.055f,.071f,.098f,.90f));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(.086f,.110f,.153f,.92f));
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(.075f,.095f,.135f,.97f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(.20f,.30f,.42f,.60f));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(.13f,.17f,.23f,.95f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(.18f,.24f,.34f,1));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(.22f,.31f,.44f,1));
    ImGui::PushStyleColor(ImGuiCol_TitleBg, ImVec4(.05f,.06f,.09f,1));
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImVec4(.08f,.10f,.14f,1));
    ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(.22f,.74f,.97f,1));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(.22f,.74f,.97f,1));
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(.86f,.20f,.28f,1));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(.14f,.19f,.26f,.95f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(.76f,.17f,.24f,.92f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(.88f,.21f,.29f,1));
    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(.22f,.74f,.97f,.26f));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(.22f,.74f,.97f,.44f));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(.78f,.18f,.25f,.65f));
    ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(.20f,.30f,.42f,.55f));
    ImGui::PushStyleColor(ImGuiCol_PlotLines, ImVec4(.22f,.78f,.98f,1));
    ImGui::PushStyleColor(ImGuiCol_TableHeaderBg, ImVec4(.11f,.14f,.20f,1));
    ImGui::PushStyleColor(ImGuiCol_TableRowBg, ImVec4(.08f,.10f,.14f,.50f));
    ImGui::PushStyleColor(ImGuiCol_TableRowBgAlt, ImVec4(.10f,.13f,.18f,.50f));
    return true;
}

inline void PopDawnOfSorrowMenuStyle(bool applied) {
    if (!applied) return;
    ImGui::PopStyleColor(25);
    ImGui::PopStyleVar(12);
}
}
