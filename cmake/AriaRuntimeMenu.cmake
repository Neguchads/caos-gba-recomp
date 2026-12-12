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
    replace_once(source [=[    // A focused text field owns the keyboard.]=] [=[    // Search text owns keyboard events, not the game or menu navigation.
    if (recomp_runtime_ui_is_open(ui) && ImGui::GetCurrentContext() &&
        ImGui::GetIO().WantTextInput &&
        (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP)) return true;
    // A focused text field owns the keyboard.]=])
    replace_once(source [=[#include <SDL.h>]=] [=[#include <SDL.h>
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
#include "graphics/sdl_gpu_host.hpp"
#endif]=])
    replace_once(source [=[    SDL_Renderer* renderer = nullptr;]=] [=[    SDL_Renderer* renderer = nullptr;
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    aria::graphics::Sdl3GpuPresenter gpu;
    bool gpu_active = false;
#endif]=])
    replace_once(source [=[    b->renderer = SDL_CreateRenderer(b->window, -1, renderer_flags);]=] [=[
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    const auto& video = aria::config::ConfigSystem::Get().GetConfig().gpuVideo;
    using aria::graphics::GpuBackend;
    if (video.backend != GpuBackend::Legacy) {
        b->renderer = aria::graphics::CreateGpuRenderer(b->window, renderer_flags, b->gpu, video.backend);
        b->gpu_active = b->renderer != nullptr;
        if (!b->gpu_active && video.backend != GpuBackend::Auto) {
            std::fprintf(stderr, "host_window: requested SDL_GPU backend could not start.\n");
            SDL_DestroyWindow(b->window);
            delete b;
            return false;
        }
    }
#endif
    if (!b->renderer) b->renderer = SDL_CreateRenderer(b->window, -1, renderer_flags);]=])
    replace_once(source [=[    if (b->renderer)  SDL_DestroyRenderer(b->renderer);]=] [=[
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    b->gpu.Detach();
#endif
    if (b->renderer)  SDL_DestroyRenderer(b->renderer);]=])
    string(REPLACE [=[        SDL_DestroyRenderer(b->renderer);]=] [=[
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
        b->gpu.Detach();
#endif
        SDL_DestroyRenderer(b->renderer);]=] source "${source}")
    replace_once(source [=[    SDL_UpdateTexture(b->texture, nullptr, rgb888, b->base_w * 3);
    SDL_SetRenderDrawColor(b->renderer, 7, 11, 20, 255);
    SDL_RenderClear(b->renderer);]=] [=[    SDL_UpdateTexture(b->texture, nullptr, rgb888, b->base_w * 3);
    SDL_SetRenderDrawColor(b->renderer, 7, 11, 20, 255);
    SDL_RenderClear(b->renderer);
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    if (b->gpu_active) {
        const auto& video = aria::config::ConfigSystem::Get().GetConfig().gpuVideo;
        aria::graphics::PresentGpuScene(b->renderer, b->texture, b->gpu, video, b->base_w, b->base_h);
    } else
#endif
    {]=])
    replace_once(source [=[    render_touch_controls(b);
#if defined(GBARECOMP_RUNTIME_UI)
    runtime_imgui_render(b);]=] [=[    }
    render_touch_controls(b);
#if defined(GBARECOMP_RUNTIME_UI)
    runtime_imgui_render(b);]=])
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
#include "ui/native_theme.hpp"
#include "ui/menu_search.hpp"
#include <string>]=])
    replace_once(source [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);]=]
        [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);
    int theme_variant = 0;
    for (size_t s = 0; s < ui->section_count; ++s) {
        for (size_t row = 0; row < recomp_runtime_ui_section_item_count(ui, s); ++row) {
            const auto* item = recomp_runtime_ui_section_item(ui, s, row);
            if (item && item->key && std::strcmp(item->key, "display.menu_theme") == 0)
                recomp_runtime_ui_current_value(ui, item, &theme_variant);
        }
    }
    aria::ui::ApplyNativeMenuTheme(theme, theme_variant);]=])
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
    replace_once(source [=[    if (ImGui::Begin("##recomp-runtime-ui", nullptr, flags)) {]=]
        [=[    if (ImGui::Begin("##recomp-runtime-ui", nullptr, flags)) {
        static char search[96] = {};
        static bool jump_to_result = false;]=])
    replace_once(source [=[        const float close_h = touch_friendly]=] [=[        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##aria-search", "Search settings...", search, sizeof(search));
        if (ImGui::IsItemActive() && ImGui::IsKeyPressed(ImGuiKey_Escape)) search[0] = 0;
        const bool searching = aria::ui::MenuSearchMatch(search, search);
        const float close_h = touch_friendly]=])
    replace_once(source [=[        if (wide) {
            const float sidebar_w]=] [=[        if (searching) {
            ImGui::BeginChild("##aria-search-results", ImVec2(0, content_h), true);
            size_t matches = 0;
            bool chosen = false;
            for (size_t section = 0; section < ui->section_count && !chosen; ++section) {
                const size_t rows = recomp_runtime_ui_section_item_count(ui, section);
                for (size_t row = 0; row < rows; ++row) {
                    const auto* item = recomp_runtime_ui_section_item(ui, section, row);
                    if (!item) continue;
                    std::string label = std::string(ui->sections[section]) + " / " +
                        (item->label ? item->label : "");
                    const std::string hay = label + " " + (item->key ? item->key : "") +
                        " " + (item->description ? item->description : "");
                    if (!aria::ui::MenuSearchMatch(hay, search)) continue;
                    ++matches;
                    ImGui::PushID(static_cast<int>(section));
                    ImGui::PushID(static_cast<int>(row));
                    if (ImGui::Selectable(label.c_str())) {
                        // Navigation only. Selecting a search result must not
                        // toggle a setting or execute a one-shot grant.
                        recomp_runtime_ui_enter_section(ui, section);
                        ui->row_index = row;
                        search[0] = 0;
                        jump_to_result = true;
                        chosen = true;
                    }
                    ImGui::PopID();
                    ImGui::PopID();
                    if (chosen) break;
                }
            }
            if (!matches) ImGui::TextDisabled("No matching settings");
            ImGui::EndChild();
        } else if (wide) {
            const float sidebar_w]=])
    # The result selection is retained by the upstream model. Scroll the
    # selected row into view on the next normal draw without activating it.
    replace_once(source [=[void draw_items(RecompRuntimeUi *ui, const LauncherTheme &theme,
                bool touch_friendly) {]=] [=[static bool aria_jump_to_result = false;
void draw_items(RecompRuntimeUi *ui, const LauncherTheme &theme,
                bool touch_friendly) {]=])
    replace_once(source [=[        if (ImGui::IsItemHovered()) {
            ui->row_index = index;
            ui->in_section = 1;
        }]=] [=[        if (aria_jump_to_result && selected) {
            ImGui::SetScrollHereY(0.5f);
            aria_jump_to_result = false;
        } else if (!aria_jump_to_result && ImGui::IsItemHovered()) {
            ui->row_index = index;
            ui->in_section = 1;
        }]=])
    string(REPLACE "        static bool jump_to_result = false;\n" "" source "${source}")
    string(REPLACE "jump_to_result = true;" "aria_jump_to_result = true;" source "${source}")
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_ui_imgui.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY ${target}
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_ui_imgui.cpp")
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
    message(STATUS "Aria native card renderer adapter enabled")
endfunction()
