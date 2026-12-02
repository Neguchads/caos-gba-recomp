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
#include "ui/menu_hotkey.hpp"
#include "ui/menu_input_family.hpp"
#include "ui/screenshot.hpp"
#include "ui/focus_settings.hpp"
#include <atomic>]=])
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
    replace_once(source [=[bool runtime_ui_event(RecompRuntimeUi* ui, const SDL_Event& e) {]=]
        [=[bool runtime_ui_event(RecompRuntimeUi* ui, const SDL_Event& e) {
    using aria::ui::MenuInputFamily;
    if (e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN)
        aria::ui::menuInputFamily = MenuInputFamily::Keyboard;
    if (e.type == SDL_CONTROLLERBUTTONDOWN) {
        aria::ui::menuInputFamily = MenuInputFamily::Xbox;
#if SDL_VERSION_ATLEAST(2, 0, 14)
        if (auto* controller = SDL_GameControllerFromInstanceID(e.cbutton.which)) {
            switch (SDL_GameControllerGetType(controller)) {
                case SDL_CONTROLLER_TYPE_PS4:
                case SDL_CONTROLLER_TYPE_PS5:
                    aria::ui::menuInputFamily = MenuInputFamily::PlayStation;
                    break;
                case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO:
                    aria::ui::menuInputFamily = MenuInputFamily::Nintendo;
                    break;
                default: break;
            }
        }
#endif
    }]=])
    replace_once(source [=[    // A focused text field owns the keyboard.]=] [=[    // Search text owns keyboard events, not the game or menu navigation.
    if (recomp_runtime_ui_is_open(ui) && ImGui::GetCurrentContext() &&
        ImGui::GetIO().WantTextInput &&
        (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP)) return true;
    // A focused text field owns the keyboard.]=])
    replace_once(source [=[    SDL_Renderer* renderer = nullptr;]=]
        [=[    SDL_Renderer* renderer = nullptr;
    bool screenshot_pending = false;]=])
    replace_once(source [=[    // MC-WS-002: time the present itself]=]
        [=[    if (b->screenshot_pending) {
        b->screenshot_pending = false;
        aria::ui::CaptureScreenshot(b->renderer);
    }
    // MC-WS-002: time the present itself]=])
    replace_once(source [=[    while (SDL_PollEvent(&e)) {
#if defined(GBARECOMP_RUNTIME_UI)
        const bool finger_event]=]
        [=[    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_KEYDOWN && e.key.keysym.scancode == SDL_SCANCODE_F12) {
            if (!e.key.repeat) b->screenshot_pending = true;
            continue;
        }
#if defined(GBARECOMP_RUNTIME_UI)
        const bool finger_event]=])
    replace_once(source [=[    bool screenshot_pending = false;]=]
        [=[    bool screenshot_pending = false;
    std::atomic<bool> focus_muted{false};]=])
    replace_once(source [=[        rab_pull(&b->bridge, reinterpret_cast<int16_t*>(stream), frames);
        SDL_UnlockMutex(b->audio_mtx);]=]
        [=[        rab_pull(&b->bridge, reinterpret_cast<int16_t*>(stream), frames);
        SDL_UnlockMutex(b->audio_mtx);
        if (b->focus_muted.load(std::memory_order_relaxed)) SDL_memset(stream, 0, len);]=])
    replace_once(source [=[    if (b->audio_dev == 0) return;

    // Volume]=] [=[    if (b->audio_dev == 0) return;
    if (b->audio_direct && b->focus_muted.load(std::memory_order_relaxed)) return;

    // Volume]=])
    replace_once(source [=[    // Build the GBA KEYINPUT value from current keyboard state]=]
        [=[    aria::ui::windowHasFocus = (SDL_GetWindowFlags(b->window) & SDL_WINDOW_INPUT_FOCUS) != 0;
    const bool mute = !aria::ui::windowHasFocus && aria::ui::focusSettings.mute;
    const bool previously_muted = b->focus_muted.exchange(mute, std::memory_order_relaxed);
    if (mute && !previously_muted && b->audio_dev && b->audio_direct)
        SDL_ClearQueuedAudio(b->audio_dev);

    // Build the GBA KEYINPUT value from current keyboard state]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_host_window.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY gbarecomp_runtime
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(gbarecomp_runtime PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_host_window.cpp")
    target_include_directories(gbarecomp_runtime PRIVATE
        "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime")
    message(STATUS "Aria F1 native menu adapter enabled")
endfunction()

# Keep the standard row callbacks and use a fixed navigation order for Aria.
function(aria_adapt_menu_catalog target root)
    set(upstream "${root}/src/common/recomp_runtime_settings.c")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "recomp_runtime_ui_internal.h"]=]
        [=[#include "recomp_runtime_ui_internal.h"
#include "ui/menu_tabs.h"]=])
    replace_once(source [=[    RecompRuntimeUiConfig menu = standard->menu;]=]
        [=[    for (size_t i = 0; i < count; ++i)
        items[i].section = aria_menu_tab(items[i].section, items[i].key);
    RecompRuntimeUiConfig menu = standard->menu;]=])
    replace_once(source [=[    ui->owned_items = items;]=] [=[    ui->owned_items = items;
    const size_t tab_count = sizeof(aria_menu_tabs) / sizeof(aria_menu_tabs[0]);
    const char **tabs = (const char **)realloc(ui->sections, sizeof(*tabs) * tab_count);
    if (!tabs) {
        ui->owned_view_choices = view_choices;
        ui->owned_view_values = view_values;
        recomp_runtime_ui_destroy(ui);
        return NULL;
    }
    memcpy(tabs, aria_menu_tabs, sizeof(aria_menu_tabs));
    ui->sections = tabs;
    ui->section_count = tab_count;]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_settings.c"
         CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY ${target}
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_settings.c")
endfunction()

# Adapt the actual pinned ImGui renderer, not an outer ImGui style stack:
# upstream pushes its own style inside recomp_runtime_ui_render_imgui().
function(aria_adapt_ui_renderer target root)
    set(upstream "${root}/src/common/backends/imgui/runtime_ui_imgui.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "launcher_theme.h"]=] [=[#include "launcher_theme.h"
#include "ui/native_theme.hpp"
#include "ui/aria_i18n.hpp"
#include "ui/menu_glyphs.hpp"
#include "ui/menu_search.hpp"
#include <string>]=])
    replace_once(source [=[namespace {]=] [=[namespace {
bool aria_menu_portuguese = false;
const char* aria_text(const char* text) {
    return aria::ui::MenuText(aria_menu_portuguese, text);
}]=])
    replace_once(source [=[            const char *accept = ui->config.accept_label
                                     ? ui->config.accept_label : "Select";
            const char *back = ui->config.back_label
                                   ? ui->config.back_label : "Back";
            ImGui::TextDisabled(
                "%s  Select    %s  Back    D-pad / Arrows  Navigate",
                accept, back);]=] [=[            aria::ui::DrawMenuGlyph(aria::ui::menuInputFamily, true);
            ImGui::SameLine();
            ImGui::TextDisabled("%s", aria_text("Select"));
            ImGui::SameLine();
            aria::ui::DrawMenuGlyph(aria::ui::menuInputFamily, false);
            ImGui::SameLine();
            ImGui::TextDisabled("%s", aria_text("Back"));]=])
    replace_once(source [=[        value_text(ui, item, value, sizeof(value));]=]
        [=[        value_text(ui, item, value, sizeof(value));
        if (item->type != RECOMP_RUNTIME_UI_TEXT) {
            const char* localized = aria_text(value);
            if (localized != value) std::snprintf(value, sizeof(value), "%s", localized);
        }]=])
    replace_once(source [=[ImGui::TextUnformatted(ui->status);]=]
        [=[ImGui::TextUnformatted(aria_text(ui->status));]=])
    replace_once(source [=[const char *close_label = "Resume";]=]
        [=[const char *close_label = aria_text("Resume");]=])
    replace_once(source [=[ImGui::TextDisabled("Tap a section or setting");]=]
        [=[ImGui::TextDisabled("%s", aria_text("Tap a section or setting"));]=])
    replace_once(source [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);]=]
        [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);
    int theme_variant = 0;
    int language = 0;
    for (size_t s = 0; s < ui->section_count; ++s) {
        for (size_t row = 0; row < recomp_runtime_ui_section_item_count(ui, s); ++row) {
            const auto* item = recomp_runtime_ui_section_item(ui, s, row);
            if (item && item->key && std::strcmp(item->key, aria::ui::kMenuLanguageKey) == 0)
                recomp_runtime_ui_current_value(ui, item, &language);
            if (item && item->key && std::strcmp(item->key, "display.menu_theme") == 0)
                recomp_runtime_ui_current_value(ui, item, &theme_variant);
        }
    }
    aria_menu_portuguese = language == 1;
    aria::ui::ApplyNativeMenuTheme(theme, theme_variant);]=])
    replace_once(source [=[        const float row_h = item->description && item->description[0]
                                ? theme.row_height + theme.spacing_sm
                                : theme.row_height;]=] [=[        const float available = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        const float description_width = std::max(1.0f, available - 2 * theme.spacing_md);
        const float description_height = item->description && item->description[0]
            ? ImGui::CalcTextSize(aria_text(item->description), nullptr, false, description_width).y : 0.0f;
        const bool active_text = item->type == RECOMP_RUNTIME_UI_TEXT &&
            ui->editing_text && selected;
        const float text_field_space = active_text
            ? ImGui::GetFrameHeight() + theme.spacing_sm : 0.0f;
        const float row_h = std::max(theme.row_height,
            2 * theme.spacing_sm + ImGui::GetTextLineHeight() + 2 + description_height)
            + text_field_space;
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
                      label_color, aria_text(item->label ? item->label : ""));
        draw->PopClipRect();]=])
    replace_once(source [=[            draw->AddText(ImVec2(start.x + theme.spacing_md,
                                start.y + theme.spacing_sm +
                                    ImGui::GetTextLineHeight() + 2.0f),
                          u32(theme.text_muted), item->description);]=] [=[            draw->AddText(ImGui::GetFont(), ImGui::GetFontSize(),
                          ImVec2(start.x + theme.spacing_md,
                                start.y + theme.spacing_sm +
                                    ImGui::GetTextLineHeight() + 2.0f),
                          u32(theme.text_muted), aria_text(item->description), nullptr, description_width);]=])
    replace_once(source [=[            const float field_w = touch_friendly
                ? std::clamp((end.x - start.x) * 0.42f, 240.0f, 520.0f)
                : 200.0f;
            const float field_h = touch_friendly
                ? std::max(ImGui::GetFrameHeight(), row_h * 0.72f)
                : ImGui::GetFrameHeight();
            ImGui::SetCursorScreenPos(
                ImVec2(end.x - theme.spacing_md - field_w,
                       start.y + (row_h - field_h) * 0.5f));]=]
        [=[            const float field_w = description_width;
            ImGui::SetCursorScreenPos(
                ImVec2(start.x + theme.spacing_md,
                       end.y - theme.spacing_sm - ImGui::GetFrameHeight()));]=])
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
        ImGui::InputTextWithHint("##aria-search", aria_text("Search settings..."), search, sizeof(search));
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
                    std::string label = std::string(aria_text(ui->sections[section])) + " / " +
                        aria_text(item->label ? item->label : "");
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
            if (!matches) ImGui::TextDisabled("%s", aria_text("No matching settings"));
            ImGui::EndChild();
        } else if (wide) {
            const float sidebar_w]=])
    replace_once(source [=[void draw_sections(RecompRuntimeUi *ui, const LauncherTheme &theme,
                   bool enter_on_click) {]=] [=[void draw_sections(RecompRuntimeUi *ui, int columns) {
    if (!ImGui::BeginTable("##aria-tabs", columns, ImGuiTableFlags_SizingStretchSame)) return;]=])
    replace_once(source [=[        const bool selected = index == ui->section_index;]=]
        [=[        ImGui::TableNextColumn();
        const bool selected = index == ui->section_index;]=])
    replace_once(source [=[ImGui::Selectable(ui->sections[index], selected, 0,
                              ImVec2(0.0f, theme.row_height))]=]
        [=[ImGui::Selectable(aria_text(ui->sections[index]), selected, 0,
                              ImVec2(0.0f, ImGui::GetFrameHeight()))]=])
    replace_once(source [=[            ui->section_index = index;
            if (enter_on_click) recomp_runtime_ui_enter_section(ui, index);
        }
        if (ImGui::IsItemHovered()) ui->section_index = index;
        ImGui::PopID();
    }
}]=] [=[            recomp_runtime_ui_enter_section(ui, index);
        }
        ImGui::PopID();
    }
    ImGui::EndTable();
}]=])
    string(FIND "${source}" "        } else if (wide) {
            const float sidebar_w" views_start)
    string(FIND "${source}" "        ImGui::Separator();
        if (touch_friendly)" views_end)
    if(views_start LESS 0 OR views_end LESS views_start)
        message(FATAL_ERROR "Aria menu view anchors missing")
    endif()
    string(SUBSTRING "${source}" 0 ${views_start} before_views)
    string(SUBSTRING "${source}" ${views_end} -1 after_views)
    string(CONCAT source "${before_views}" [=[        } else {
            draw_sections(ui, wide ? 4 : 2);
            const float items_h = std::max(1.0f, ImGui::GetContentRegionAvail().y - footer_h);
            ImGui::BeginChild("##aria-tab-cards", ImVec2(0, items_h), true);
            draw_items(ui, theme, touch_friendly);
            ImGui::EndChild();
        }

]=] "${after_views}")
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
    if(MSVC)
        target_compile_options(${target} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:/utf-8>")
    endif()
    message(STATUS "Aria native card renderer adapter enabled")
endfunction()
