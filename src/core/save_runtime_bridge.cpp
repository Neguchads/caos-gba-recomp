#include "core/save_runtime_bridge.hpp"

#include "core/save_interop.hpp"
#include "ui/save_transfer_status.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <span>
#include <string>
#include <vector>

namespace {
void write_status(char* output, std::size_t capacity,
                  const std::string& message) {
    if (output && capacity)
        std::snprintf(output, capacity, "%s", message.c_str());
    aria::ui::SetSaveTransferStatus(message);
}
}

extern "C" int aria_sram_transfer(
    int operation, const char* transfer_path, const char* battery_path,
    const std::uint8_t* live_bytes, std::size_t live_size,
    std::uint8_t* imported_bytes, std::size_t imported_capacity,
    char* status, std::size_t status_capacity) {
    using namespace aria::core;
    if (!battery_path || !*battery_path || (!live_bytes && live_size)) {
        write_status(status, status_capacity, "SRAM transfer failed: invalid save context.");
        return 0;
    }

    const std::span<const std::uint8_t> live(live_bytes, live_size);
    const std::filesystem::path battery(battery_path);
    auto backup_directory = battery.parent_path() / "backups" / "sram";
    if (backup_directory.empty())
        backup_directory = std::filesystem::current_path() / "backups" / "sram";

    std::string error;
    bool ok = false;
    try {
        if (operation == ARIA_SRAM_BACKUP) {
            ok = BackupSram(backup_directory, battery, live, error);
            write_status(status, status_capacity,
                         ok ? "SRAM backup created." : "SRAM backup failed: " + error);
            return ok ? 1 : 0;
        }
        if (!transfer_path || !*transfer_path) {
            write_status(status, status_capacity, "Choose a .sav file first.");
            return 0;
        }
        if (operation == ARIA_SRAM_IMPORT) {
            if (!imported_bytes || imported_capacity < kAriaSramSize) {
                write_status(status, status_capacity, "SRAM import failed: output buffer is too small.");
                return 0;
            }
            if (!ImportSram(transfer_path, battery, backup_directory, live, error)) {
                write_status(status, status_capacity, "SRAM import failed: " + error);
                return 0;
            }
            std::vector<std::uint8_t> imported;
            if (!ReadSramFile(battery, imported, true, error) ||
                imported.size() != kAriaSramSize) {
                write_status(status, status_capacity, "SRAM import committed but could not reload it: " + error);
                return 0;
            }
            std::copy(imported.begin(), imported.end(), imported_bytes);
            write_status(status, status_capacity, "SRAM imported.");
            return 1;
        }
        if (operation == ARIA_SRAM_EXPORT) {
            ok = ExportSram(transfer_path, live, error);
            write_status(status, status_capacity,
                         ok ? "SRAM exported." : "SRAM export failed: " + error);
            return ok ? 1 : 0;
        }
        write_status(status, status_capacity, "SRAM transfer failed: unknown operation.");
        return 0;
    } catch (const std::exception& exception) {
        write_status(status, status_capacity,
                     std::string("SRAM transfer failed: ") + exception.what());
        return 0;
    }
}
