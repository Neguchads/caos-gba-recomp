#pragma once

#include <cstddef>
#include <cstdint>

enum AriaSramTransferOperation : int {
    ARIA_SRAM_BACKUP = 1,
    ARIA_SRAM_IMPORT = 2,
    ARIA_SRAM_EXPORT = 3,
};

extern "C" int aria_sram_transfer(
    int operation, const char* transfer_path, const char* battery_path,
    const std::uint8_t* live_bytes, std::size_t live_size,
    std::uint8_t* imported_bytes, std::size_t imported_capacity,
    char* status, std::size_t status_capacity);
