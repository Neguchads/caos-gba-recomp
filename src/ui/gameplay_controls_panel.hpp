#pragma once

#include "imgui.h"
#include "ui/gameplay_control_capture.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <string>

namespace aria::ui {
namespace controls_panel {
using input::BindingDevice;

enum class PadGlyph { Text, Cross, Circle, Square, Triangle };

struct PadLabel {
    const char* text;
    PadGlyph glyph = PadGlyph::Text;
};

inline const char* DeviceName(BindingDevice device, bool portuguese) {
    switch (device) {
        case BindingDevice::Keyboard: return portuguese ? "Teclado" : "Keyboard";
        case BindingDevice::Mouse: return "Mouse";
        case BindingDevice::Gamepad: return portuguese ? "Controle" : "Gamepad";
    }
    return "";
}

inline const char* SlotName(size_t slot, bool portuguese) {
    if (slot == 0) return portuguese ? "Primário" : "Primary";
    return portuguese ? "Secundário" : "Secondary";
}

inline const char* ActionName(size_t bit, bool portuguese) {
    constexpr std::array english{
        "Jump", "Attack", "Map", "Pause", "Move right", "Move left",
        "Move up", "Move down", "Use soul", "Backdash",
    };
    constexpr std::array brazilianPortuguese{
        "Pular", "Atacar", "Mapa", "Pausar", "Mover à direita", "Mover à esquerda",
        "Mover para cima", "Mover para baixo", "Usar alma", "Recuar",
    };
    static_assert(english.size() == input::kGameplayActionCount);
    return portuguese ? brazilianPortuguese[bit] : english[bit];
}

inline PadLabel GamepadLabel(int code, bool portuguese) {
    // Binding codes are SDL controller buttons plus one. Zero is unbound.
    if (code == input::kReservedGamepadGuideCode)
        return {portuguese ? "Guia (reservado)" : "Guide (reserved)"};
    constexpr std::array xbox{
        "A", "B", "X", "Y", "View", "Xbox", "Menu", "LS", "RS", "LB", "RB",
        "^", "v", "<", ">", "Share", "P1", "P2", "P3", "P4", "Touchpad",
    };
    constexpr std::array playstation{
        "Cross", "Circle", "Square", "Triangle", "Share", "PS", "Options", "L3",
        "R3", "L1", "R1", "^", "v", "<", ">", "Mic", "P1", "P2", "P3", "P4", "Touchpad",
    };
    constexpr std::array playstationPortuguese{"Cruz", "Círculo", "Quadrado", "Triângulo"};
    constexpr std::array playstationGlyphs{PadGlyph::Cross, PadGlyph::Circle,
        PadGlyph::Square, PadGlyph::Triangle};
    constexpr std::array nintendo{
        "A", "B", "X", "Y", "-", "Home", "+", "LS", "RS", "L", "R",
        "^", "v", "<", ">", "Capture", "P1", "P2", "P3", "P4", "Touchpad",
    };

    auto index = static_cast<size_t>(code - 1);
    if (index >= xbox.size()) return {portuguese ? "Botão" : "Button"};
    switch (controlsPadFamily) {
        case ControlsPadFamily::PlayStation:
            if (index < playstationGlyphs.size()) {
                return {portuguese ? playstationPortuguese[index] : playstation[index],
                        playstationGlyphs[index]};
            }
            return {playstation[index]};
        case ControlsPadFamily::Nintendo:
            if (!controlsNintendoUsesLabels && index < 4) index ^= 1;
            return {nintendo[index]};
        case ControlsPadFamily::Xbox: return {xbox[index]};
    }
    return {xbox[index]};
}

inline PadLabel InputLabel(BindingDevice device, int code, bool portuguese) {
    if (code == 0) return {portuguese ? "Sem vínculo" : "Unbound"};
    if (device == BindingDevice::Gamepad) return GamepadLabel(code, portuguese);
    if (device == BindingDevice::Mouse) {
        // SDL numbers mouse buttons left, middle, right, X1 and X2.
        constexpr std::array names{"LMB", "MMB", "RMB", "X1", "X2"};
        constexpr std::array portugueseNames{"Esq.", "Meio", "Dir.", "X1", "X2"};
        return {portuguese ? portugueseNames.at(code - 1) : names.at(code - 1)};
    }
    const auto& label = gameplayKeyLabels.at(code);
    return {label.empty() ? (portuguese ? "Tecla" : "Key") : label.c_str()};
}

inline void DrawPadGlyph(PadGlyph glyph) {
    const auto min = ImGui::GetItemRectMin();
    const auto max = ImGui::GetItemRectMax();
    const ImVec2 center((min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f);
    const float radius = std::min(max.x - min.x, max.y - min.y) * 0.23f;
    const ImVec2 tl(center.x - radius, center.y - radius);
    const ImVec2 br(center.x + radius, center.y + radius);
    auto* draw = ImGui::GetWindowDrawList();
    const ImU32 color = ImGui::GetColorU32(ImGuiCol_Text);
    switch (glyph) {
        case PadGlyph::Cross:
            draw->AddLine(tl, br, color, 1.5f);
            draw->AddLine(ImVec2(br.x, tl.y), ImVec2(tl.x, br.y), color, 1.5f);
            break;
        case PadGlyph::Circle:
            draw->AddCircle(center, radius, color, 0, 1.5f);
            break;
        case PadGlyph::Square:
            draw->AddRect(tl, br, color, 0, ImDrawFlags_None, 1.5f);
            break;
        case PadGlyph::Triangle:
            draw->AddTriangle(ImVec2(center.x, tl.y), br, ImVec2(tl.x, br.y), color, 1.5f);
            break;
        case PadGlyph::Text: break;
    }
}

inline void DrawCell(BindingCell cell, bool portuguese) {
    const int boundCode = displayedGameplayBindings.Get(cell.device, cell.bit, cell.slot);
    const auto label = InputLabel(cell.device, boundCode, portuguese);
    const bool capturingCell = controlCapture && controlCapture->device == cell.device &&
        controlCapture->bit == cell.bit && controlCapture->slot == cell.slot;
    const float available = ImGui::GetContentRegionAvail().x;
    const float clearWidth = ImGui::GetFrameHeight();
    const float spacing = ImGui::GetStyle().ItemInnerSpacing.x;
    const float bindingWidth = std::max(1.0f, available - clearWidth - spacing);
    ImGui::PushID(static_cast<int>(cell.device));
    ImGui::PushID(static_cast<int>(cell.bit));
    ImGui::PushID(static_cast<int>(cell.slot));
    const char* caption = capturingCell ? "..." : label.glyph == PadGlyph::Text ? label.text : "";
    const auto buttonLabel = std::string(caption) + "###binding";
    if (ImGui::Button(buttonLabel.c_str(), ImVec2(bindingWidth, 0))) controlCapture = cell;
    if (!capturingCell) {
        DrawPadGlyph(label.glyph);
        ImGui::SetItemTooltip("%s · %s", SlotName(cell.slot, portuguese), label.text);
    }
    ImGui::SameLine(0.0f, spacing);
    ImGui::BeginDisabled(boundCode == 0);
    if (ImGui::Button("×###clear", ImVec2(clearWidth, 0))) controlClear = cell;
    ImGui::SetItemTooltip("%s", portuguese ? "Limpar vínculo" : "Clear binding");
    ImGui::EndDisabled();
    ImGui::PopID();
    ImGui::PopID();
    ImGui::PopID();
}

inline void DrawBindingsTable(const char* id, const BindingDevice* devices, size_t deviceCount,
                              bool portuguese) {
    const int columnCount = 1 + static_cast<int>(deviceCount * input::kBindingSlots);
    if (!ImGui::BeginTable(id, columnCount,
                           ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchSame)) return;

    ImGui::TableSetupColumn(portuguese ? "Ação" : "Action", ImGuiTableColumnFlags_WidthStretch, 1.25f);
    for (size_t device = 0; device < deviceCount; ++device) {
        for (size_t slot = 0; slot < input::kBindingSlots; ++slot) {
            char header[64];
            if (deviceCount > 1) {
                std::snprintf(header, sizeof(header), "%s\n%s", DeviceName(devices[device], portuguese),
                              SlotName(slot, portuguese));
            } else {
                std::snprintf(header, sizeof(header), "%s", SlotName(slot, portuguese));
            }
            ImGui::TableSetupColumn(header);
        }
    }
    ImGui::TableHeadersRow();

    for (size_t bit = 0; bit < input::kGameplayActionCount; ++bit) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextWrapped("%s", ActionName(bit, portuguese));
        for (size_t index = 0; index < deviceCount; ++index) {
            for (size_t slot = 0; slot < input::kBindingSlots; ++slot) {
                ImGui::TableNextColumn();
                DrawCell(BindingCell{devices[index], bit, slot}, portuguese);
            }
        }
    }
    ImGui::EndTable();
}

inline void DrawCommandButton(const char* label, ControlsCommand command, bool sameLine) {
    const float required = ImGui::CalcTextSize(label, nullptr, true).x +
        ImGui::GetStyle().FramePadding.x * 2.0f + ImGui::GetStyle().ItemSpacing.x;
    const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
    if (sameLine && ImGui::GetItemRectMax().x + required < right) ImGui::SameLine();
    if (ImGui::Button(label)) controlsCommand = command;
}
} // namespace controls_panel

inline void DrawGameplayControlsPanel(bool portuguese) {
    using namespace controls_panel;
    mouseCaptureTarget = {};
    if (controlsSaveFailed) {
        ImGui::TextWrapped("%s", portuguese ? "Não foi possível salvar os controles." :
                                              "Could not save the controls.");
    }
    if (controlCapture) {
        ImGui::SetScrollY(0);
        const BindingCell cell = *controlCapture;
        ImGui::TextWrapped("%s · %s · %s", ActionName(cell.bit, portuguese),
                           DeviceName(cell.device, portuguese), SlotName(cell.slot, portuguese));
        if (cell.device == BindingDevice::Mouse) {
            ImGui::Button(portuguese ? "Clique aqui com o botão desejado###capture_target" :
                                     "Click here with the desired button###capture_target",
                          ImVec2(-1, ImGui::GetFrameHeightWithSpacing()));
            const auto min = ImGui::GetItemRectMin();
            const auto max = ImGui::GetItemRectMax();
            const auto* draw = ImGui::GetWindowDrawList();
            const auto clipMin = draw->GetClipRectMin();
            const auto clipMax = draw->GetClipRectMax();
            mouseCaptureTarget.left = std::max(min.x, clipMin.x);
            mouseCaptureTarget.top = std::max(min.y, clipMin.y);
            mouseCaptureTarget.right = std::min(max.x, clipMax.x);
            mouseCaptureTarget.bottom = std::min(max.y, clipMax.y);
        } else {
            ImGui::TextWrapped("%s", portuguese ? "Pressione o botão ou a tecla desejada." :
                                                  "Press the desired button or key.");
        }
        if (ImGui::Button(portuguese ? "Cancelar###cancel_capture" : "Cancel###cancel_capture")) {
            controlCapture.reset();
            mouseCaptureTarget = {};
        }
    }

    ImGui::BeginDisabled(controlCapture.has_value());
    DrawCommandButton(portuguese ? "Clássico GBA###classic" : "Classic GBA###classic",
                      ControlsCommand::ClassicGba, false);
    DrawCommandButton(portuguese ? "WASD e mouse###wasd" : "WASD and mouse###wasd",
                      ControlsCommand::PcWasd, true);
    DrawCommandButton(portuguese ? "Restaurar padrão###reset" : "Restore defaults###reset",
                      ControlsCommand::RestoreDefaults, true);
    DrawCommandButton(portuguese ? "Limpar tudo###clear_all" : "Clear all###clear_all",
                      ControlsCommand::ClearAll, true);

    constexpr std::array devices{BindingDevice::Keyboard, BindingDevice::Mouse, BindingDevice::Gamepad};
    if (ImGui::GetContentRegionAvail().x >= 820.0f) {
        DrawBindingsTable("bindings", devices.data(), devices.size(), portuguese);
    } else if (ImGui::BeginTabBar("binding_device")) {
        for (const auto device : devices) {
            ImGui::PushID(static_cast<int>(device));
            if (ImGui::BeginTabItem(DeviceName(device, portuguese))) {
                DrawBindingsTable("bindings", &device, 1, portuguese);
                ImGui::EndTabItem();
            }
            ImGui::PopID();
        }
        ImGui::EndTabBar();
    }
    ImGui::EndDisabled();
}

} // namespace aria::ui
