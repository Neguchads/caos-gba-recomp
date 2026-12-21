#pragma once

#include <mutex>
#include <string>
#include <utility>

namespace aria::ui {

inline std::mutex saveTransferStatusMutex;
inline std::string saveTransferStatus;

inline void SetSaveTransferStatus(std::string value) {
    std::lock_guard lock(saveTransferStatusMutex);
    saveTransferStatus = std::move(value);
}

inline std::string GetSaveTransferStatus() {
    std::lock_guard lock(saveTransferStatusMutex);
    return saveTransferStatus;
}

} // namespace aria::ui
