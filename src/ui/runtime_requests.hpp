#pragma once

#include <atomic>

namespace aria::ui {

inline std::atomic_bool screenshotRequested{false};
inline std::atomic_bool quitRequested{false};

inline void RequestScreenshot() {
    screenshotRequested.store(true, std::memory_order_release);
}

inline bool ConsumeScreenshotRequest() {
    return screenshotRequested.exchange(false, std::memory_order_acq_rel);
}

inline void RequestRuntimeQuit() {
    quitRequested.store(true, std::memory_order_release);
}

inline bool ConsumeRuntimeQuitRequest() {
    return quitRequested.exchange(false, std::memory_order_acq_rel);
}

} // namespace aria::ui
