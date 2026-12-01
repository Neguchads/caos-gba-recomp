#pragma once
#include <filesystem>
#include <string>
#include <system_error>
#include <utility>

namespace aria::core {
// Preserve the previous complete battery file on every write/rename error.
// The staging directory is a sibling (same filesystem), and its creation
// excludes competing cooperating writers. No destructive rename fallback.
// This is atomic replacement, not an fsync/power-loss durability guarantee.
template<class Writer>
bool CommitBatterySave(const std::filesystem::path& target, Writer&& writer, std::string& error) {
    namespace fs = std::filesystem;
    const fs::path stage(target.string() + ".battery-write-lock");
    std::error_code ec;
    if (!fs::create_directory(stage, ec) || ec) {
        error = "Cannot acquire battery save staging directory: " + stage.string();
        return false;
    }
    struct Cleanup {
        fs::path path;
        ~Cleanup() { std::error_code ignored; fs::remove_all(path, ignored); }
    } cleanup{stage};
    const auto temp = stage / "new.sav";
    if (!std::forward<Writer>(writer)(temp.string(), error)) return false;
    fs::rename(temp, target, ec);
    if (ec) {
        error = "Battery save replacement failed; previous file retained: " + ec.message();
        return false;
    }
    return true;
}
inline std::filesystem::path BatterySlotPath(const std::filesystem::path& battery,
                                              const std::filesystem::path& rom, int slot) {
    auto p = battery.empty() ? rom : battery;
    const auto suffix = ".state" + std::to_string(slot);
    if (battery.empty() || p.extension() == ".sav" || p.extension() == ".SAV")
        p.replace_extension(suffix);
    else p += suffix;
    return p;
}
}
