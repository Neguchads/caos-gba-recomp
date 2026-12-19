#pragma once

namespace aria::ui {

struct FocusSettings {
    bool pause = false;
    bool mute = false;
};

// Window event polling and the runtime loop run on the same thread.
// The audio callback reads a separate atomic snapshot owned by its backend.
inline FocusSettings focusSettings;
inline bool windowHasFocus = true;

inline bool PauseForFocus() {
    return !windowHasFocus && focusSettings.pause;
}

} // namespace aria::ui
