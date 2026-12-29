#pragma once

#include "input/gameplay_bindings.hpp"

#include <array>
#include <cstddef>
#include <optional>
#include <string>

namespace aria::ui {

enum class ControlsCommand { None, ClearAll, RestoreDefaults, ClassicGba, PcWasd };
enum class ControlsPadFamily { Xbox, PlayStation, Nintendo };

struct BindingCell {
    input::BindingDevice device;
    std::size_t bit;
    std::size_t slot;
};

struct MouseCaptureTarget {
    float left = 0;
    float top = 0;
    float right = 0;
    float bottom = 0;

    bool Contains(float x, float y) const {
        return x >= left && x < right && y >= top && y < bottom;
    }
};

// All controls state is shared between rendering and the SDL event pump
// running on the same host thread.
inline std::optional<BindingCell> controlCapture;
inline std::optional<BindingCell> controlClear;
inline ControlsCommand controlsCommand = ControlsCommand::None;
inline ControlsPadFamily controlsPadFamily = ControlsPadFamily::Xbox;
inline bool controlsNintendoUsesLabels = true;
inline bool controlsSaveFailed = false;
inline MouseCaptureTarget mouseCaptureTarget;
inline input::GameplayBindings displayedGameplayBindings;
inline std::array<std::string, 512> gameplayKeyLabels;
inline bool (*saveGameplayBindings)(const input::GameplayBindings&, bool customized) = nullptr;

} // namespace aria::ui
