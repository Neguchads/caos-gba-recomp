#pragma once

#include "core/save_transaction.hpp"
#include <array>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <span>
#include <vector>

extern "C" void recompui_sha256_compute(const uint8_t*, std::size_t, uint8_t[32]);

namespace aria::core {
inline constexpr std::size_t kAriaSramSize = 32 * 1024;
inline constexpr char kSaveTransferPath[] = "aria.sram.path";
inline constexpr char kSaveImport[] = "aria.sram.import";
inline constexpr char kSaveExport[] = "aria.sram.export";

inline bool ReadSramFile(const std::filesystem::path& path, std::vector<uint8_t>& bytes,
                         bool exactSize, std::string& error) {
    namespace fs = std::filesystem;
    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) {
        error = "Choose a readable SRAM file.";
        return false;
    }
    const auto size = fs::file_size(path, ec);
    if (ec || size > kAriaSramSize || (exactSize && size != kAriaSramSize)) {
        error = "Expected an SRAM file of 32 KiB.";
        return false;
    }
    std::ifstream stream(path, std::ios::binary);
    bytes.resize(static_cast<std::size_t>(size));
    if (!stream || (size && !stream.read(reinterpret_cast<char*>(bytes.data()), bytes.size())) ||
        stream.peek() != std::char_traits<char>::eof() || stream.bad()) {
        error = "SRAM file changed or could not be read.";
        return false;
    }
    return true;
}

inline bool WriteSramFile(const std::filesystem::path& path,
                          std::span<const uint8_t> bytes) {
    std::ofstream stream(path, std::ios::binary);
    if (!bytes.empty())
        stream.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    stream.close();
    return static_cast<bool>(stream);
}

inline std::string SramDigest(std::span<const uint8_t> bytes) {
    std::array<uint8_t, 32> digest{};
    recompui_sha256_compute(bytes.data(), bytes.size(), digest.data());
    constexpr char digits[] = "0123456789abcdef";
    std::string hex;
    for (uint8_t byte : digest) {
        hex.push_back(digits[byte >> 4]);
        hex.push_back(digits[byte & 15]);
    }
    return hex;
}

inline bool BackupSram(const std::filesystem::path& directory,
                       const std::filesystem::path& battery,
                       std::span<const uint8_t> live, std::string& error) {
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::create_directories(directory, ec);
    if (ec) {
        error = "Cannot create SRAM backup directory: " + ec.message();
        return false;
    }
    const auto stamp = std::chrono::system_clock::now().time_since_epoch().count();
    fs::path backup;
    for (unsigned suffix = 0; suffix < 100; ++suffix) {
        backup = directory / ("aria-sram-" + std::to_string(stamp) + "-" + std::to_string(suffix));
        if (fs::create_directory(backup, ec)) break;
        backup.clear();
        if (ec) break;
    }
    if (backup.empty()) {
        error = "Cannot reserve a new SRAM backup.";
        return false;
    }

    std::ofstream manifest(backup / "SHA256SUMS", std::ios::binary);
    const auto writeBackup = [&](const char* name, std::span<const uint8_t> bytes) {
        if (!WriteSramFile(backup / name, bytes)) return false;
        manifest << SramDigest(bytes) << "  " << name << '\n';
        return static_cast<bool>(manifest);
    };
    const bool hasDiskSave = fs::exists(battery, ec);
    std::vector<uint8_t> disk;
    if (ec || (hasDiskSave && !ReadSramFile(battery, disk, false, error)) ||
        !writeBackup("live.sav", live) ||
        (hasDiskSave && !writeBackup("previous.sav", disk))) {
        error = "Could not finish SRAM backup in " + backup.string();
        return false;
    }
    manifest.close();
    if (!manifest) {
        error = "Could not write SRAM backup hashes.";
        return false;
    }
    return true;
}

inline bool ImportSram(const std::filesystem::path& source,
                       const std::filesystem::path& battery,
                       const std::filesystem::path& backups,
                       std::span<const uint8_t> live,
                       std::string& error) {
    if (live.size() != kAriaSramSize) {
        error = "The active cartridge does not use 32 KiB SRAM.";
        return false;
    }
    std::vector<uint8_t> candidate;
    if (!ReadSramFile(source, candidate, true, error)) return false;
    return CommitBatterySave(battery, [&](const std::string& staged, std::string& why) {
        if (!WriteSramFile(staged, candidate)) {
            why = "Could not stage the imported SRAM.";
            return false;
        }
        return BackupSram(backups, battery, live, why);
    }, error);
}

inline bool ExportSram(const std::filesystem::path& output, std::span<const uint8_t> live,
                       std::string& error) {
    namespace fs = std::filesystem;
    if (live.size() != kAriaSramSize) {
        error = "The active cartridge does not use 32 KiB SRAM.";
        return false;
    }
    auto stage = output;
    stage += ".aria-export";
    std::error_code ec;
    if (!fs::create_directory(stage, ec)) {
        error = "Could not reserve a temporary export directory.";
        return false;
    }
    const auto staged = stage / "new.sav";
    const bool written = WriteSramFile(staged, live);
    if (written) fs::create_hard_link(staged, output, ec);
    std::error_code ignored;
    fs::remove(staged, ignored);
    fs::remove(stage, ignored);
    if (!written || ec) {
        error = "Could not publish export. Choose a new .sav path on the local drive.";
        return false;
    }
    return true;
}
} // namespace aria::core
