#pragma once

#include "imgui.h"
#include "launcher_theme.h"
#include "recomp_runtime_ui_internal.h"
#include "ui/aria_i18n.hpp"
#include "ui/menu_search.hpp"
#include "ui/native_theme.hpp"
#include "ui/runtime_requests.hpp"
#include "ui/save_transfer_status.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <string>

namespace aria::ui {
namespace home_detail {

inline const RecompRuntimeUi* homeNavigationUi = nullptr;
inline int homeFocus = 0;
inline bool homeExtraSlotsExpanded = false;
inline ImVec2 homeFocusMin{};
inline ImVec2 homeFocusMax{};
inline bool homeFocusRectValid = false;
inline constexpr int kHomeLanguageFocus = 0;
inline constexpr int kHomePauseFocus = 1;
inline constexpr int kHomeMuteFocus = 2;
inline constexpr int kHomeSlotFocusStart = 3;
inline constexpr int kHomePathFocus = 33;
inline constexpr int kHomeBackupFocus = 34;
inline constexpr int kHomeImportFocus = 35;
inline constexpr int kHomeExportFocus = 36;
inline constexpr int kHomeScreenshotFocus = 37;
inline constexpr int kHomeResumeFocus = 38;
inline constexpr int kHomeDefaultsFocus = 39;
inline constexpr int kHomeQuitFocus = 40;
inline constexpr int kHomeFocusCount = 41;

inline int HomeFocusIndex(const RecompRuntimeUi* ui) {
    if (homeNavigationUi != ui) {
        homeNavigationUi = ui;
        homeFocus = 0;
        homeExtraSlotsExpanded = false;
    }
    return homeFocus;
}

inline const RecompRuntimeUiItem* find_item(RecompRuntimeUi* ui,
                                             const char* key,
                                             size_t* row_out = nullptr) {
    if (!ui || !key) return nullptr;
    const size_t count = recomp_runtime_ui_section_item_count(ui, ui->section_index);
    for (size_t row = 0; row < count; ++row) {
        const auto* item = recomp_runtime_ui_section_item(ui, ui->section_index, row);
        if (item && item->key && std::strcmp(item->key, key) == 0) {
            if (row_out) *row_out = row;
            return item;
        }
    }
    return nullptr;
}

inline const RecompRuntimeUiItem* find_item_any_section(RecompRuntimeUi* ui,
                                                         const char* key,
                                                         size_t* row_out = nullptr) {
    if (!ui || !key) return nullptr;
    for (size_t section = 0; section < ui->section_count; ++section) {
        const size_t count = recomp_runtime_ui_section_item_count(ui, section);
        for (size_t row = 0; row < count; ++row) {
            const auto* item = recomp_runtime_ui_section_item(ui, section, row);
            if (item && item->key && std::strcmp(item->key, key) == 0) {
                if (row_out) *row_out = row;
                return item;
            }
        }
    }
    return nullptr;
}

inline void focus_item(RecompRuntimeUi* ui, size_t row) {
    if (!ui) return;
    ui->row_index = row;
    ui->in_section = 1;
}

inline bool set_value(RecompRuntimeUi* ui, const RecompRuntimeUiItem* item,
                      size_t row, int value) {
    if (!ui || !item || !ui->config.callbacks.set_value ||
        !recomp_runtime_ui_item_enabled(ui, item)) return false;
    focus_item(ui, row);
    return ui->config.callbacks.set_value(ui->config.callbacks.context, item, value) != 0;
}

inline bool set_value_without_navigation(RecompRuntimeUi* ui,
                                         const RecompRuntimeUiItem* item,
                                         int value) {
    if (!ui || !item || !ui->config.callbacks.set_value ||
        !recomp_runtime_ui_item_enabled(ui, item)) return false;
    return ui->config.callbacks.set_value(ui->config.callbacks.context, item, value) != 0;
}

inline bool run_action(RecompRuntimeUi* ui, const RecompRuntimeUiItem* item,
                       size_t row) {
    if (!ui || !item || !ui->config.callbacks.run_action ||
        !recomp_runtime_ui_item_enabled(ui, item)) return false;
    focus_item(ui, row);
    return ui->config.callbacks.run_action(ui->config.callbacks.context, item) != 0;
}

inline int choice_index(const RecompRuntimeUiItem* item, int value) {
    if (!item) return -1;
    for (size_t i = 0; i < item->choice_count; ++i) {
        const int candidate = item->choice_values
            ? item->choice_values[i]
            : item->minimum + static_cast<int>(i);
        if (candidate == value) return static_cast<int>(i);
    }
    return -1;
}

inline int choice_value(const RecompRuntimeUiItem* item, int index) {
    if (!item || index < 0 || static_cast<size_t>(index) >= item->choice_count) return 0;
    return item->choice_values ? item->choice_values[index]
                               : item->minimum + index;
}

inline bool is_home_card_item(const RecompRuntimeUiItem* item) {
    if (!item || !item->key) return false;
    constexpr const char* keys[] = {
        "system.state_slot", "system.state_slot_mask",
        RECOMP_RUNTIME_UI_KEY_SAVE_STATE, RECOMP_RUNTIME_UI_KEY_LOAD_STATE,
        RECOMP_RUNTIME_UI_KEY_RESUME, "aria.sram.path", "aria.sram.backup",
        "aria.sram.import", "aria.sram.export", "aria.settings.defaults",
    };
    for (const char* key : keys)
        if (std::strcmp(item->key, key) == 0) return true;
    return std::strcmp(item->key, "display.menu_language") == 0;
}

inline bool home_card(const char*, const char* title, ImVec2) {
    ImFont* font = ImGui::GetFont();
    const float font_size = ImGui::GetFontSize() * 1.08f;
    const ImVec2 title_size = font->CalcTextSizeA(font_size, 4096.0f, 0.0f, title);
    ImGui::GetWindowDrawList()->AddText(
        font, font_size, ImGui::GetCursorScreenPos(),
        IM_COL32(56, 189, 247, 255), title);
    ImGui::Dummy(ImVec2(title_size.x, font_size + 7.0f));
    ImGui::Separator();
    return true;
}

inline void end_home_card() {}

inline bool home_slot_action_enabled(RecompRuntimeUi* ui,
                                     const RecompRuntimeUiItem* action_item,
                                     bool row_enabled) {
    if (!row_enabled || !action_item) return false;
    const bool is_load_action = action_item->key &&
        std::strcmp(action_item->key, RECOMP_RUNTIME_UI_KEY_LOAD_STATE) == 0;
    return is_load_action || recomp_runtime_ui_item_enabled(ui, action_item);
}

inline bool home_button(RecompRuntimeUi* ui, const RecompRuntimeUiItem* item,
                       size_t row, const char* label, ImVec2 size,
                       bool enabled = true, int focus_index = -1) {
    const bool callback_enabled = item && recomp_runtime_ui_item_enabled(ui, item);
    enabled = enabled && callback_enabled;
    if (!enabled) ImGui::BeginDisabled();
    const bool selected = focus_index >= 0
        ? HomeFocusIndex(ui) == focus_index
        : ui && ui->in_section && ui->row_index == row;
    if (selected) ImGui::PushStyleColor(ImGuiCol_Button,
                                       ImVec4(.76f, .17f, .24f, .95f));
    const bool pressed = ImGui::Button(label, size);
    if (selected) {
        homeFocusMin = ImGui::GetItemRectMin();
        homeFocusMax = ImGui::GetItemRectMax();
        homeFocusRectValid = true;
    }
    if (selected) ImGui::PopStyleColor();
    if (!enabled) ImGui::EndDisabled();
    if (pressed && enabled) {
        if (focus_index >= 0) homeFocus = focus_index;
        run_action(ui, item, row);
    }
    return pressed && enabled;
}

inline bool home_slot_action_button(RecompRuntimeUi* ui,
                                    const RecompRuntimeUiItem* action_item,
                                    size_t action_row,
                                    const RecompRuntimeUiItem* slot_item,
                                    size_t slot_row, int slot,
                                    const char* label, int focus_index,
                                    bool enabled) {
    enabled = enabled && slot_item &&
        home_slot_action_enabled(ui, action_item, enabled);
    if (!enabled) ImGui::BeginDisabled();
    const bool focused = HomeFocusIndex(ui) == focus_index;
    if (focused) ImGui::PushStyleColor(ImGuiCol_Button,
                                       ImVec4(.76f, .17f, .24f, .95f));
    const bool pressed = ImGui::Button(label, ImVec2(96.0f, 30.0f));
    if (focused) {
        homeFocusMin = ImGui::GetItemRectMin();
        homeFocusMax = ImGui::GetItemRectMax();
        homeFocusRectValid = true;
        ImGui::PopStyleColor();
    }
    if (!enabled) ImGui::EndDisabled();
    if (pressed && enabled) {
        homeFocus = focus_index;
        if (set_value(ui, slot_item, slot_row, slot))
            run_action(ui, action_item, action_row);
    }
    return pressed && enabled;
}

inline void draw_language(RecompRuntimeUi* ui, bool portuguese) {
    const auto* item = find_item_any_section(ui, "display.menu_language");
    if (!item || item->type != RECOMP_RUNTIME_UI_CHOICE ||
        !item->choices || !item->choice_count ||
        !ui->config.callbacks.get_value) return;
    int value = 0;
    if (!recomp_runtime_ui_current_value(ui, item, &value)) return;
    int index = choice_index(item, value);
    if (index < 0) return;
    const bool focused = HomeFocusIndex(ui) == kHomeLanguageFocus;
    if (focused) ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(.36f, .12f, .16f, 1.0f));
    const float available = ImGui::GetContentRegionAvail().x;
    const float label_width = ImGui::CalcTextSize(
        MenuText(portuguese, "Interface language")).x;
    const float combo_width = std::max(120.0f, available - label_width - 18.0f);
    ImGui::SetNextItemWidth(combo_width);
    const bool combo_open = ImGui::BeginCombo("##aria-home-menu-language",
                          MenuText(portuguese, item->choices[index]));
    if (ImGui::IsItemActivated()) homeFocus = kHomeLanguageFocus;
    if (combo_open) {
        for (size_t option = 0; option < item->choice_count; ++option) {
            const bool selected = static_cast<int>(option) == index;
            if (ImGui::Selectable(MenuText(portuguese, item->choices[option]), selected)) {
                set_value_without_navigation(ui, item,
                    choice_value(item, static_cast<int>(option)));
                index = static_cast<int>(option);
            }
            if (selected) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine(0.0f, 8.0f);
    ImGui::AlignTextToFramePadding();
    ImGui::TextDisabled("%s", MenuText(portuguese, "Interface language"));
    if (focused) ImGui::PopStyleColor();
    if (focused) {
        homeFocusMin = ImGui::GetItemRectMin();
        homeFocusMax = ImGui::GetItemRectMax();
        homeFocusRectValid = true;
    }
}

inline void draw_focus_option(RecompRuntimeUi* ui, const char* key,
                              const char* label, int focus_index,
                              bool portuguese) {
    size_t row = 0;
    const auto* item = find_item_any_section(ui, key, &row);
    if (!item || !ui->config.callbacks.get_value) return;
    int value = 0;
    if (!ui->config.callbacks.get_value(ui->config.callbacks.context, item, &value)) return;
    bool enabled = value != 0;
    const bool focused = HomeFocusIndex(ui) == focus_index;
    if (focused) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(.98f, .97f, .95f, 1.0f));
    if (ImGui::Checkbox(MenuText(portuguese, label), &enabled)) {
        homeFocus = focus_index;
        set_value_without_navigation(ui, item, enabled ? 1 : 0);
    }
    if (focused) {
        homeFocusMin = ImGui::GetItemRectMin();
        homeFocusMax = ImGui::GetItemRectMax();
        homeFocusRectValid = true;
        ImGui::GetWindowDrawList()->AddRect(
            ImVec2(homeFocusMin.x - 3.0f, homeFocusMin.y - 2.0f),
            ImVec2(homeFocusMax.x + 3.0f, homeFocusMax.y + 2.0f),
            IM_COL32(194, 42, 58, 230), ImGui::GetStyle().FrameRounding);
    }
    if (focused) ImGui::PopStyleColor();
}

inline int state_slot_mask(RecompRuntimeUi* ui) {
    if (!ui || !ui->config.callbacks.get_value) return 0;
    static const RecompRuntimeUiItem mask_item{
        "system.state_slot_mask", "System", "State slot availability", "",
        RECOMP_RUNTIME_UI_INT, 0, 1023, 1, nullptr, 0, nullptr};
    int mask = 0;
    ui->config.callbacks.get_value(ui->config.callbacks.context, &mask_item, &mask);
    return mask;
}

inline bool state_slot_exists(int mask, int slot) {
    return slot >= 1 && slot <= 10 && (mask & (1 << (slot - 1))) != 0;
}

inline void draw_state_slots(RecompRuntimeUi* ui, bool portuguese) {
    size_t slot_row = 0, save_row = 0, load_row = 0;
    const auto* slot_item = find_item(ui, "system.state_slot", &slot_row);
    const auto* save_item = find_item(ui, RECOMP_RUNTIME_UI_KEY_SAVE_STATE, &save_row);
    const auto* load_item = find_item(ui, RECOMP_RUNTIME_UI_KEY_LOAD_STATE, &load_row);
    if (!slot_item || slot_item->type != RECOMP_RUNTIME_UI_INT) return;
    int selected_slot = slot_item->minimum;
    if (!recomp_runtime_ui_current_value(ui, slot_item, &selected_slot)) return;
    const int slots = std::clamp(slot_item->maximum, 1, 10);
    const int mask = state_slot_mask(ui);
    const int visible_slots = homeExtraSlotsExpanded ? slots : std::min(slots, 5);
    const float row_height = std::max(32.0f, ImGui::GetFrameHeight() + 7.0f);
    const float extra_slot_button_height = slots > 5 && !homeExtraSlotsExpanded
        ? ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.y : 0.0f;
    const float card_height = 48.0f + visible_slots * row_height + 20.0f +
                              extra_slot_button_height;
    if (!home_card("##aria-home-states",
                   MenuText(portuguese, "Quick Save States (Slots 1-5)"),
                   ImVec2(0.0f, card_height))) {
        end_home_card();
        return;
    }
    if (ImGui::BeginTable("##aria-home-slot-list", 3,
                          ImGuiTableFlags_SizingStretchProp |
                              ImGuiTableFlags_NoSavedSettings)) {
        ImGui::TableSetupColumn("##slot", ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableSetupColumn("##save", ImGuiTableColumnFlags_WidthFixed, 104.0f);
        ImGui::TableSetupColumn("##load", ImGuiTableColumnFlags_WidthFixed, 104.0f);
        for (int slot = 1; slot <= visible_slots; ++slot) {
            ImGui::TableNextRow(ImGuiTableRowFlags_None, row_height);
            ImGui::PushID(slot);
            const bool selected = slot == selected_slot;
            const int focus_base = kHomeSlotFocusStart + (slot - 1) * 3;
            const bool slot_exists = state_slot_exists(mask, slot);
            char slot_label[32];
            std::snprintf(slot_label, sizeof(slot_label), "%s %d",
                          MenuText(portuguese, "Slot"), slot);
            ImGui::TableSetColumnIndex(0);
            const bool slot_focused = HomeFocusIndex(ui) == focus_base;
            if (selected || slot_focused) ImGui::PushStyleColor(ImGuiCol_Text,
                slot_focused ? ImVec4(.98f, .88f, .88f, 1.0f)
                             : ImVec4(.92f, .95f, .98f, 1.0f));
            if (ImGui::Selectable(slot_label, selected,
                                  ImGuiSelectableFlags_SpanAllColumns)) {
                homeFocus = focus_base;
                set_value(ui, slot_item, slot_row, slot);
            }
            if (slot_focused) {
                homeFocusMin = ImGui::GetItemRectMin();
                homeFocusMax = ImGui::GetItemRectMax();
                homeFocusRectValid = true;
            }
            if (selected || slot_focused) ImGui::PopStyleColor();
            ImGui::SameLine(0.0f, 8.0f);
            ImGui::TextDisabled("[%s]", MenuText(portuguese,
                slot_exists ? "Present" : "Empty"));
            ImGui::TableSetColumnIndex(1);
            const bool can_save = save_item &&
                recomp_runtime_ui_item_enabled(ui, save_item);
            home_slot_action_button(ui, save_item, save_row, slot_item, slot_row,
                                    slot, MenuText(portuguese, "Save"),
                                    focus_base + 1, can_save);
            ImGui::TableSetColumnIndex(2);
            const bool can_load = slot_exists && load_item;
            home_slot_action_button(ui, load_item, load_row, slot_item, slot_row,
                                    slot, MenuText(portuguese, "Load"),
                                    focus_base + 2, can_load);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (slots > 5 && !homeExtraSlotsExpanded) {
        const int expand_focus = kHomeSlotFocusStart + 5 * 3;
        const bool focused = HomeFocusIndex(ui) == expand_focus;
        if (focused) ImGui::PushStyleColor(ImGuiCol_Button,
                                           ImVec4(.76f, .17f, .24f, .95f));
        if (ImGui::Button(MenuText(portuguese, "Show slots 6-10"), ImVec2(-1.0f, 26.0f))) {
            homeExtraSlotsExpanded = true;
            homeFocus = expand_focus;
        }
        if (focused) {
            homeFocusMin = ImGui::GetItemRectMin();
            homeFocusMax = ImGui::GetItemRectMax();
            homeFocusRectValid = true;
            ImGui::PopStyleColor();
        }
    }
    end_home_card();
}

inline void draw_sram_path(RecompRuntimeUi* ui, bool portuguese) {
    size_t row = 0;
    const auto* item = find_item(ui, "aria.sram.path", &row);
    if (!item || item->type != RECOMP_RUNTIME_UI_TEXT) return;
    const bool enabled = recomp_runtime_ui_item_enabled(ui, item);
    if (!enabled) ImGui::BeginDisabled();
    ImGui::TextUnformatted(MenuText(portuguese, "SRAM file path (.sav)"));
    if (!ui->editing_text)
        recomp_runtime_ui_current_text(ui, item, ui->edit_buffer,
                                       sizeof(ui->edit_buffer));
    const bool selected = ui->in_section && ui->row_index == row;
    const bool focused = HomeFocusIndex(ui) == kHomePathFocus;
    if (!selected && ui->editing_text) ui->editing_text = 0;
    if (focused && !ui->editing_text) ImGui::SetKeyboardFocusHere();
    if (focused) ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(.36f, .12f, .16f, 1.0f));
    ImGui::SetNextItemWidth(-1.0f);
    if (ImGui::InputText("##aria-home-sram-path", ui->edit_buffer,
                         sizeof(ui->edit_buffer),
                         ImGuiInputTextFlags_EnterReturnsTrue |
                             ImGuiInputTextFlags_AutoSelectAll)) {
        focus_item(ui, row);
        recomp_runtime_ui_commit_text(ui, item, ui->edit_buffer);
        ui->editing_text = 0;
    } else if (ImGui::IsItemActivated()) {
        homeFocus = kHomePathFocus;
        focus_item(ui, row);
        if (!ui->editing_text) {
            recomp_runtime_ui_current_text(ui, item, ui->edit_buffer,
                                           sizeof(ui->edit_buffer));
            ui->editing_text = 1;
        }
    } else if (selected && ui->editing_text && ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        ui->editing_text = 0;
    }
    if (focused) ImGui::PopStyleColor();
    if (!enabled) ImGui::EndDisabled();
}

inline void draw_save_utilities(RecompRuntimeUi* ui, bool portuguese) {
    size_t backup_row = 0;
    const auto* backup = find_item(ui, "aria.sram.backup", &backup_row);
    if (!backup) return;
    const float gap = ImGui::GetStyle().ItemSpacing.x;
    const auto status = GetSaveTransferStatus();
    const float available = ImGui::GetContentRegionAvail().x;
    const float status_width = std::max(1.0f, available -
        2.0f * ImGui::GetStyle().WindowPadding.x);
    const float status_height = status.empty() ? 0.0f :
        ImGui::CalcTextSize(status.c_str(), nullptr, false, status_width).y +
            ImGui::GetStyle().ItemSpacing.y;
    const float card_height = 74.0f + ImGui::GetFrameHeight() +
        status_height;
    if (!home_card("##aria-home-save-utilities",
                   MenuText(portuguese, "Save Backup & Capture"),
                   ImVec2(0.0f, card_height))) {
        end_home_card();
        return;
    }
    const float button_available = ImGui::GetContentRegionAvail().x;
    const float button_width = std::max(1.0f, (button_available - gap) * 0.5f);
    ImGui::PushID("backup");
    home_button(ui, backup, backup_row,
                MenuText(portuguese, "Backup Save (.sav)"),
                ImVec2(button_width, 30.0f), true, kHomeBackupFocus);
    ImGui::PopID();
    ImGui::SameLine(0.0f, gap);
    const bool focused = HomeFocusIndex(ui) == kHomeScreenshotFocus;
    if (focused) ImGui::PushStyleColor(ImGuiCol_Button,
                                       ImVec4(.76f, .17f, .24f, .95f));
    if (ImGui::Button(MenuText(portuguese, "Capture Screen (F12)"),
                      ImVec2(button_width, 30.0f))) {
        homeFocus = kHomeScreenshotFocus;
        RequestScreenshot();
    }
    if (focused) {
        homeFocusMin = ImGui::GetItemRectMin();
        homeFocusMax = ImGui::GetItemRectMax();
        homeFocusRectValid = true;
        ImGui::PopStyleColor();
    }
    if (!status.empty()) {
        const auto localized_status = MenuStatusText(portuguese, status);
        ImGui::TextWrapped("%s", localized_status.c_str());
    }
    end_home_card();
}

inline void draw_sram_interop(RecompRuntimeUi* ui, bool portuguese) {
    size_t import_row = 0, export_row = 0;
    const auto* import_item = find_item(ui, "aria.sram.import", &import_row);
    const auto* export_item = find_item(ui, "aria.sram.export", &export_row);
    if (!import_item && !export_item) return;
    const float gap = ImGui::GetStyle().ItemSpacing.x;
    const float card_height = 118.0f + 2.0f * ImGui::GetFrameHeight();
    if (!home_card("##aria-home-sram-interop",
                   MenuText(portuguese, "Import & Export SRAM (.sav)"),
                   ImVec2(0.0f, card_height))) {
        end_home_card();
        return;
    }
    const float button_available = ImGui::GetContentRegionAvail().x;
    const float button_width = std::max(1.0f, (button_available - gap) * 0.5f);
    draw_sram_path(ui, portuguese);
    ImGui::PushID("import");
    home_button(ui, import_item, import_row,
                MenuText(portuguese, "Import SRAM"),
                ImVec2(button_width, 30.0f), true, kHomeImportFocus);
    ImGui::PopID();
    ImGui::SameLine(0.0f, gap);
    ImGui::PushID("export");
    home_button(ui, export_item, export_row,
                MenuText(portuguese, "Export SRAM"),
                ImVec2(button_width, 30.0f), true, kHomeExportFocus);
    ImGui::PopID();
    end_home_card();
}

} // namespace home_detail

inline void DrawDawnHome(RecompRuntimeUi* ui, bool portuguese) {
    using namespace home_detail;
    homeFocusRectValid = false;
    const float session_height = ImGui::GetTextLineHeightWithSpacing() * 4.0f +
                                 ImGui::GetFrameHeight() + 70.0f;
    if (home_card("##aria-home-session",
                  MenuText(portuguese, "Session & Language"),
                  ImVec2(0.0f, session_height))) {
        ImGui::TextWrapped("%s", MenuText(portuguese,
            "AriaRecomp GBA runtime. Press F1 anytime to adjust display, graphics, audio, controls, quick saves or language."));
        ImGui::TextDisabled("%s", MenuText(portuguese,
            "Active engine: Castlevania: Aria of Sorrow  |  SDL2 runtime"));
        ImGui::Spacing();
        draw_language(ui, portuguese);
        ImGui::Spacing();
        draw_focus_option(ui, "display.pause_unfocused",
                          "Pause when unfocused", kHomePauseFocus, portuguese);
        ImGui::SameLine(0.0f, 20.0f);
        draw_focus_option(ui, "audio.mute_unfocused",
                          "Mute when unfocused", kHomeMuteFocus, portuguese);
    }
    end_home_card();
    ImGui::Spacing();

    draw_state_slots(ui, portuguese);
    ImGui::Spacing();
    draw_save_utilities(ui, portuguese);
    ImGui::Spacing();
    draw_sram_interop(ui, portuguese);
    ImGui::Spacing();
    size_t resume_row = 0, defaults_row = 0;
    const auto* resume = find_item(ui, RECOMP_RUNTIME_UI_KEY_RESUME, &resume_row);
    const auto* defaults = find_item(ui, "aria.settings.defaults", &defaults_row);
    const bool compact = ImGui::GetContentRegionAvail().x < 450.0f;
    const float resume_width = compact ? -1.0f : 130.0f;
    const float defaults_width = compact ? -1.0f : 150.0f;
    const float quit_width = compact ? -1.0f : 110.0f;
    if (!compact) {
        const float total = 440.0f;
        ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX(),
                                      ImGui::GetWindowWidth() -
                                          ImGui::GetStyle().WindowPadding.x - total));
    }
    home_button(ui, resume, resume_row, MenuText(portuguese, "Resume"),
                ImVec2(resume_width, 34.0f), true, kHomeResumeFocus);
    if (!compact) ImGui::SameLine();
    home_button(ui, defaults, defaults_row,
                MenuText(portuguese, "Restore defaults"), ImVec2(defaults_width, 34.0f),
                true, kHomeDefaultsFocus);
    if (!compact) ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(.55f, .13f, .18f, .95f));
    if (HomeFocusIndex(ui) == kHomeQuitFocus)
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(.74f, .16f, .20f, .98f));
    if (ImGui::Button(MenuText(portuguese, "Quit"), ImVec2(quit_width, 34.0f))) {
        RequestRuntimeQuit();
    }
    if (HomeFocusIndex(ui) == kHomeQuitFocus) ImGui::PopStyleColor();
    ImGui::PopStyleColor();

    if (homeFocusRectValid) {
        const ImVec2 window_pos = ImGui::GetWindowPos();
        const ImVec2 content_min = ImGui::GetWindowContentRegionMin();
        const ImVec2 content_max = ImGui::GetWindowContentRegionMax();
        const ImVec2 visible_min(window_pos.x + content_min.x,
                                 window_pos.y + content_min.y);
        const ImVec2 visible_max(window_pos.x + content_max.x,
                                 window_pos.y + content_max.y);
        float scroll = ImGui::GetScrollY();
        if (homeFocusMin.y < visible_min.y)
            scroll -= visible_min.y - homeFocusMin.y;
        else if (homeFocusMax.y > visible_max.y)
            scroll += homeFocusMax.y - visible_max.y;
        if (scroll != ImGui::GetScrollY()) ImGui::SetScrollY(scroll);
    }
}

inline bool HandleDawnHomeInput(RecompRuntimeUi* ui,
                               RecompRuntimeUiInput input,
                               int pressed, int repeat) {
    using namespace home_detail;
    if (!ui || !ui->open || ui->section_index != 0 || !ui->in_section ||
        ui->editing_text || menuSearchOpen) return false;
    HomeFocusIndex(ui);
    if (!pressed) return true;
    if (input == RECOMP_RUNTIME_UI_INPUT_BACK) {
        if (!repeat) recomp_runtime_ui_leave_section(ui);
        return true;
    }
    if (input == RECOMP_RUNTIME_UI_INPUT_UP ||
        input == RECOMP_RUNTIME_UI_INPUT_DOWN ||
        input == RECOMP_RUNTIME_UI_INPUT_LEFT ||
        input == RECOMP_RUNTIME_UI_INPUT_RIGHT) {
        if (repeat) return true;
        const int delta = input == RECOMP_RUNTIME_UI_INPUT_UP ||
                          input == RECOMP_RUNTIME_UI_INPUT_LEFT ? -1 : 1;
        homeFocus = (homeFocus + delta + kHomeFocusCount) % kHomeFocusCount;
        if (homeFocus >= kHomeSlotFocusStart + 5 * 3 &&
            homeFocus < kHomePathFocus)
            homeExtraSlotsExpanded = true;
        return true;
    }
    if (input != RECOMP_RUNTIME_UI_INPUT_ACCEPT || repeat) return true;

    size_t row = 0;
    if (homeFocus == kHomeLanguageFocus) {
        const auto* item = find_item_any_section(ui, "display.menu_language", &row);
        int value = 0;
        if (item && item->choice_count && recomp_runtime_ui_current_value(ui, item, &value)) {
            const int index = choice_index(item, value);
            set_value_without_navigation(ui, item,
                choice_value(item, (index + 1) % static_cast<int>(item->choice_count)));
        }
        return true;
    }
    if (homeFocus == kHomePauseFocus || homeFocus == kHomeMuteFocus) {
        const auto* item = find_item_any_section(ui,
            homeFocus == kHomePauseFocus ? "display.pause_unfocused"
                                         : "audio.mute_unfocused");
        int value = 0;
        if (item && ui->config.callbacks.get_value &&
            ui->config.callbacks.get_value(ui->config.callbacks.context, item, &value))
            set_value_without_navigation(ui, item, value ? 0 : 1);
        return true;
    }
    if (homeFocus >= kHomeSlotFocusStart && homeFocus < kHomePathFocus) {
        const int slot_index = (homeFocus - kHomeSlotFocusStart) / 3;
        const int action_index = (homeFocus - kHomeSlotFocusStart) % 3;
        const int slot = slot_index + 1;
        if (slot_index >= 5) homeExtraSlotsExpanded = true;
        const auto* slot_item = find_item(ui, "system.state_slot", &row);
        if (slot_item) set_value(ui, slot_item, row, slot);
        if (action_index == 0) return true;
        const auto* action_item = find_item(ui,
            action_index == 1 ? RECOMP_RUNTIME_UI_KEY_SAVE_STATE
                              : RECOMP_RUNTIME_UI_KEY_LOAD_STATE, &row);
        if (action_item && (action_index == 1 ||
                            state_slot_exists(state_slot_mask(ui), slot)))
            run_action(ui, action_item, row);
        return true;
    }
    if (homeFocus == kHomePathFocus) {
        const auto* item = find_item(ui, "aria.sram.path", &row);
        if (item && recomp_runtime_ui_item_enabled(ui, item)) {
            focus_item(ui, row);
            recomp_runtime_ui_current_text(ui, item, ui->edit_buffer,
                                           sizeof(ui->edit_buffer));
            ui->editing_text = 1;
        }
        return true;
    }
    if (homeFocus >= kHomeBackupFocus && homeFocus <= kHomeExportFocus) {
        const char* keys[] = {"aria.sram.backup", "aria.sram.import", "aria.sram.export"};
        const auto* item = find_item(ui, keys[homeFocus - kHomeBackupFocus], &row);
        run_action(ui, item, row);
        return true;
    }
    if (homeFocus == kHomeScreenshotFocus) {
        RequestScreenshot();
        return true;
    }
    if (homeFocus == kHomeResumeFocus) {
        const auto* item = find_item(ui, RECOMP_RUNTIME_UI_KEY_RESUME, &row);
        if (item) run_action(ui, item, row);
        else recomp_runtime_ui_close(ui);
        return true;
    }
    if (homeFocus == kHomeDefaultsFocus) {
        const auto* item = find_item(ui, "aria.settings.defaults", &row);
        run_action(ui, item, row);
        return true;
    }
    if (homeFocus == kHomeQuitFocus) RequestRuntimeQuit();
    return true;
}

} // namespace aria::ui
