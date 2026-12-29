#pragma once

#include <array>
#include <string>

namespace aria::ui {

enum class MenuInputFamily { Keyboard, Xbox, PlayStation, Nintendo };
inline MenuInputFamily menuInputFamily = MenuInputFamily::Keyboard;
inline MenuInputFamily gameplayPadFamily = MenuInputFamily::Xbox;
inline bool nintendoPadUsesLabels = true;
inline constexpr std::array gameplayActionNames{
    "Jump", "Attack", "Map", "Pause", "Move right", "Move left",
    "Move up", "Move down", "Use soul", "Backdash",
};
inline std::array<std::string, gameplayActionNames.size()> gameplayKeyNames;

} // namespace aria::ui
