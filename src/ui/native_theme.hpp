#pragma once
#include "launcher_theme.h"
namespace aria::ui {
// Apply tokens to the actual renderer before it builds the scoped ImGui
// style and draw-list cards. No global state, no new menu or binding layer.
inline void ApplyNativeMenuTheme(LauncherTheme& t) {
    t.background = lng_rgba(.055f,.06f,.085f,1);
    t.background2 = lng_rgba(.09f,.075f,.115f,1);
    t.panel = lng_rgba(.085f,.09f,.12f,1);
    t.panel_hovered = lng_rgba(.18f,.13f,.19f,1);
    t.control = lng_rgba(.13f,.135f,.18f,1);
    t.control_hovered = lng_rgba(.25f,.15f,.22f,1);
    t.border = lng_rgba(.23f,.25f,.32f,1);
    t.accent = lng_rgba(.70f,.28f,.42f,1);
    t.accent_dim = lng_rgba(.42f,.16f,.26f,1);
    t.accent2 = lng_rgba(.86f,.70f,.40f,1);
    t.text = lng_rgba(.95f,.94f,.97f,1);
    t.text_muted = lng_rgba(.70f,.71f,.77f,1);
    t.focus_ring = lng_rgba(.90f,.72f,.45f,1);
    t.radius_sm = 8;
    t.radius_lg = 14;
    t.spacing_sm = 8;
    t.spacing_md = 12;
    t.spacing_lg = 18;
    t.row_height = 48;
    t.scanlines = 0;
}
}
