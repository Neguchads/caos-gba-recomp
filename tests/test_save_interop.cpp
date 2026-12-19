#include "core/save_interop.hpp"
#include "core/save_runtime_bridge.hpp"
#include "ui/save_transfer_status.hpp"

#include <algorithm>
#include <cassert>
#include <iterator>

namespace fs = std::filesystem;
using namespace aria::core;

int main() {
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto root = fs::temp_directory_path() / ("aria-save-interop-test-" + std::to_string(stamp));
    assert(fs::create_directory(root));
    const auto battery = root / "active.sav";
    const auto input = root / "incoming.sav";
    const auto output = root / "exported.sav";
    const auto backups = root / "backups";
    const std::vector<uint8_t> oldDisk(kAriaSramSize, 0x11);
    const std::vector<uint8_t> live(kAriaSramSize, 0x22);
    const std::vector<uint8_t> incoming(kAriaSramSize, 0x33);
    const std::array<uint8_t, 3> invalid{1, 2, 3};
    std::string error;

    const auto expect = [&](const fs::path& path, const std::vector<uint8_t>& expected) {
        std::vector<uint8_t> actual;
        assert(ReadSramFile(path, actual, true, error));
        assert(actual == expected);
    };
    assert(WriteSramFile(battery, oldDisk));
    assert(WriteSramFile(input, invalid));
    assert(!ImportSram(input, battery, backups, live, error));
    expect(battery, oldDisk);
    assert(!fs::exists(backups));

    assert(WriteSramFile(input, incoming));
    assert(fs::create_directory(battery.string() + ".battery-write-lock"));
    assert(!ImportSram(input, battery, backups, live, error));
    expect(battery, oldDisk);
    assert(fs::remove(battery.string() + ".battery-write-lock"));
    const auto blockedBackup = root / "backup-is-a-file";
    assert(WriteSramFile(blockedBackup, invalid));
    assert(!ImportSram(input, battery, blockedBackup, live, error));
    expect(battery, oldDisk);

    assert(ImportSram(input, battery, backups, live, error));
    expect(battery, incoming);
    expect(input, incoming);
    const auto backup = fs::directory_iterator(backups)->path();
    expect(backup / "previous.sav", oldDisk);
    expect(backup / "live.sav", live);
    std::ifstream manifest(backup / "SHA256SUMS", std::ios::binary);
    const std::string lines(std::istreambuf_iterator<char>(manifest), {});
    manifest.close();
    assert(lines == SramDigest(live) + "  live.sav\n" +
                    SramDigest(oldDisk) + "  previous.sav\n");
    assert(SramDigest(invalid) == "039058c6f2c0cb492c533b0a4d14ef77cc0f78abccced5287d84a1a2011cfb81");

    assert(ExportSram(output, live, error));
    expect(output, live);
    assert(!ExportSram(output, incoming, error));
    expect(output, live);
    assert(!fs::exists(output.string() + ".aria-export"));

    const auto bridged_export = root / "bridged-export.sav";
    std::array<uint8_t, kAriaSramSize> imported{};
    char status[512]{};
    assert(aria_sram_transfer(ARIA_SRAM_BACKUP, "", battery.string().c_str(),
                              live.data(), live.size(), nullptr, 0,
                              status, sizeof(status)));
    assert(std::string(status) == "SRAM backup created.");
    assert(fs::is_directory(root / "backups" / "sram"));
    assert(aria_sram_transfer(ARIA_SRAM_IMPORT, input.string().c_str(),
                              battery.string().c_str(), live.data(), live.size(),
                              imported.data(), imported.size(),
                              status, sizeof(status)));
    assert(std::equal(imported.begin(), imported.end(), incoming.begin()));
    assert(std::string(status) == "SRAM imported.");
    assert(aria::ui::GetSaveTransferStatus() == status);
    assert(aria_sram_transfer(ARIA_SRAM_EXPORT, bridged_export.string().c_str(),
                              battery.string().c_str(), live.data(), live.size(),
                              nullptr, 0, status, sizeof(status)));
    expect(bridged_export, live);
    assert(std::string(status) == "SRAM exported.");
    const auto bridge_invalid = root / "bridge-invalid.sav";
    assert(WriteSramFile(bridge_invalid,
                         std::vector<uint8_t>(invalid.begin(), invalid.end())));
    assert(!aria_sram_transfer(ARIA_SRAM_IMPORT, bridge_invalid.string().c_str(),
                               battery.string().c_str(), live.data(), live.size(),
                               imported.data(), imported.size(),
                               status, sizeof(status)));
    assert(std::string(status).find("32 KiB") != std::string::npos);
    fs::remove_all(root);
}
