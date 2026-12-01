function(replace_once variable before after)
    string(FIND "${${variable}}" "${before}" pos)
    if(pos EQUAL -1)
        message(FATAL_ERROR "Aria F1 adapter: reviewed upstream anchor missing")
    endif()
    string(LENGTH "${before}" len)
    math(EXPR rest "${pos}+${len}")
    string(SUBSTRING "${${variable}}" "${rest}" -1 tail)
    string(FIND "${tail}" "${before}" duplicate)
    if(NOT duplicate EQUAL -1)
        message(FATAL_ERROR "Aria F1 adapter: upstream anchor is ambiguous")
    endif()
    string(REPLACE "${before}" "${after}" result "${${variable}}")
    set(${variable} "${result}" PARENT_SCOPE)
endfunction()

# Narrow source adapter for the reviewed GBARecomp host_window.cpp pin.
# Never edit the submodule or generated game code. Fail closed if the
# expected upstream source anchors drift. Output stays in the build tree.
function(aria_adapt_runtime_menu)
    set(upstream "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime/host_window.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "host_window.h"]=] [=[#include "host_window.h"
#include "ui/menu_hotkey.hpp"]=])
    replace_once(source [=[    if (!ui) return false;
    if (e.type == SDL_KEYDOWN && e.key.keysym.scancode == SDL_SCANCODE_ESCAPE &&]=] [=[    if (!ui) return false;
    if ((e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) &&
        e.key.keysym.scancode == SDL_SCANCODE_F1) {
        const auto mods = e.key.keysym.mod;
        const auto action = aria::ui::ResolveF1(e.type == SDL_KEYDOWN, e.key.repeat != 0,
            (mods & KMOD_CTRL) != 0, (mods & KMOD_SHIFT) != 0,
            (mods & KMOD_ALT) != 0, (mods & KMOD_GUI) != 0);
        if (action == aria::ui::F1Action::ToggleMenu) {
            if (recomp_runtime_ui_is_open(ui)) recomp_runtime_ui_close(ui);
            else recomp_runtime_ui_open(ui);
            return true;
        }
        // Modified shortcuts pass through only while the menu is closed.
        if (action == aria::ui::F1Action::Ignore || recomp_runtime_ui_is_open(ui)) return true;
        return false;
    }
    if (e.type == SDL_KEYDOWN && e.key.keysym.scancode == SDL_SCANCODE_ESCAPE &&]=])
    replace_once(source [=[            } else if (sym >= SDLK_F1 && sym <= SDLK_F9) {
                int slot = static_cast<int>(sym - SDLK_F1) + 1;]=] [=[            } else if (sym == SDLK_F1) {
#if defined(GBARECOMP_RUNTIME_UI)
                if (b->runtime_ui) {
                    const auto action = aria::ui::ResolveF1(true, false,
                        (mods & KMOD_CTRL) != 0, (mods & KMOD_SHIFT) != 0,
                        (mods & KMOD_ALT) != 0, (mods & KMOD_GUI) != 0);
                    if (action == aria::ui::F1Action::LoadSlotOne) ev.load_slot = 1;
                    if (action == aria::ui::F1Action::SaveSlotOne) ev.save_slot = 1;
                } else
#endif
                {
                    if (mods & KMOD_SHIFT) ev.save_slot = 1;
                    else ev.load_slot = 1;
                }
            } else if (sym >= SDLK_F2 && sym <= SDLK_F9) {
                int slot = static_cast<int>(sym - SDLK_F1) + 1;]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_host_window.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY gbarecomp_runtime
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(gbarecomp_runtime PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_host_window.cpp")
    target_include_directories(gbarecomp_runtime PRIVATE
        "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime")
    message(STATUS "Aria F1 native menu adapter enabled")
endfunction()

# Adapt the actual pinned ImGui renderer, not an outer ImGui style stack:
# upstream pushes its own style inside recomp_runtime_ui_render_imgui().
function(aria_adapt_ui_renderer target root)
    set(upstream "${root}/src/common/backends/imgui/runtime_ui_imgui.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "launcher_theme.h"]=] [=[#include "launcher_theme.h"
#include "ui/native_theme.hpp"]=])
    replace_once(source [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);]=]
        [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);
    aria::ui::ApplyNativeMenuTheme(theme);]=])
    replace_once(source [=[        const float row_h = item->description && item->description[0]
                                ? theme.row_height + theme.spacing_sm
                                : theme.row_height;]=] [=[        const float available = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        const float description_width = std::max(1.0f, available - 2 * theme.spacing_md);
        const float description_height = item->description && item->description[0]
            ? ImGui::CalcTextSize(item->description, nullptr, false, description_width).y : 0.0f;
        const float row_h = std::max(theme.row_height,
            2 * theme.spacing_sm + ImGui::GetTextLineHeight() + 2 + description_height);
        ImDrawList* card_draw = ImGui::GetWindowDrawList();
        const ImVec2 card_end(start.x + available, start.y + row_h);
        card_draw->AddRectFilled(start, card_end, u32(theme.control, enabled ? 1.0f : 0.45f), theme.radius_sm);
        card_draw->AddRect(start, card_end, u32(selected ? theme.focus_ring : theme.border),
                           theme.radius_sm, 0, selected ? theme.focus_ring_width : 1.0f);]=])
    replace_once(source [=[        draw->AddText(ImVec2(start.x + theme.spacing_md,
                            start.y + theme.spacing_sm),
                      label_color, item->label ? item->label : "");]=] [=[        const float label_right = std::max(start.x + theme.spacing_md,
            end.x - theme.spacing_md - ImGui::CalcTextSize(value).x - step_controls_w - theme.spacing_sm);
        draw->PushClipRect(ImVec2(start.x + theme.spacing_md, start.y),
                           ImVec2(label_right, end.y), true);
        draw->AddText(ImVec2(start.x + theme.spacing_md,
                            start.y + theme.spacing_sm),
                      label_color, item->label ? item->label : "");
        draw->PopClipRect();]=])
    replace_once(source [=[            draw->AddText(ImVec2(start.x + theme.spacing_md,
                                start.y + theme.spacing_sm +
                                    ImGui::GetTextLineHeight() + 2.0f),
                          u32(theme.text_muted), item->description);]=] [=[            draw->AddText(ImGui::GetFont(), ImGui::GetFontSize(),
                          ImVec2(start.x + theme.spacing_md,
                                start.y + theme.spacing_sm +
                                    ImGui::GetTextLineHeight() + 2.0f),
                          u32(theme.text_muted), item->description, nullptr, description_width);]=])
    replace_once(source [=[            ImGui::SameLine();
            const float subtitle_w = ImGui::CalcTextSize(ui->config.subtitle).x;
            ImGui::SetCursorPosX(ImGui::GetWindowWidth() -
                                 ImGui::GetStyle().WindowPadding.x - subtitle_w);
            ImGui::TextDisabled("%s", ui->config.subtitle);]=] [=[            if (wide) {
                ImGui::SameLine();
                const float subtitle_w = ImGui::CalcTextSize(ui->config.subtitle).x;
                ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX(), ImGui::GetWindowWidth() -
                                     ImGui::GetStyle().WindowPadding.x - subtitle_w));
            }
            ImGui::TextDisabled("%s", ui->config.subtitle);]=])
    replace_once(source [=[        const float content_h = ImGui::GetContentRegionAvail().y - footer_h;]=]
        [=[        const float content_h = std::max(1.0f, ImGui::GetContentRegionAvail().y - footer_h);]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_ui_imgui.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY ${target}
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_ui_imgui.cpp")
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
    message(STATUS "Aria native card renderer adapter enabled")
endfunction()
