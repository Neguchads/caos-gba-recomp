# Narrow source adapter for the reviewed GBARecomp host_window.cpp pin.
# Never edit the submodule or generated game code. Fail closed if the
# expected upstream source anchors drift. Output stays in the build tree.
function(aria_adapt_runtime_menu)
    set(upstream "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime/host_window.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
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
    replace_once(source [=[#include "host_window.h"]=] [=[#include "host_window.h"
#include "ui/menu_hotkey.hpp"]=])
    replace_once(source [=[#include "imgui.h"]=] [=[#include "imgui.h"
#include "ui/native_theme.hpp"]=])
    replace_once(source [=[        recomp_runtime_ui_render_imgui(b->runtime_ui);]=] [=[        aria::ui::NativeMenuTheme theme;
        recomp_runtime_ui_render_imgui(b->runtime_ui);]=])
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
