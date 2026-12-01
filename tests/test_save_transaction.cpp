#include "core/save_transaction.hpp"
#include <cassert>
#include <fstream>
#include <iterator>
#include <filesystem>
#include <string>
namespace fs = std::filesystem;
using namespace aria::core;
int main() {
    const auto root = fs::current_path() / "battery-transaction-fixture";
    fs::remove_all(root);
    fs::create_directory(root);
    const auto save = root / "player.sav";
    std::string err;
    auto put = [](const std::string& path, const std::string& data) {
        std::ofstream out(path, std::ios::binary);
        out << data;
        out.close();
        return static_cast<bool>(out);
    };
    auto get = [](const fs::path& path) {
        std::ifstream in(path, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(in), {});
    };
    assert(put(save.string(), "old"));
    assert(!CommitBatterySave(save, [&](const std::string& tmp, std::string&) {
        put(tmp, "partial");
        return false;
    }, err));
    assert(get(save) == "old");
    assert(CommitBatterySave(save, [&](const std::string& tmp, std::string&) {
        return put(tmp, "new");
    }, err));
    assert(get(save) == "new");
    fs::create_directory(save.string() + ".battery-write-lock");
    assert(!CommitBatterySave(save, [&](const std::string&, std::string&) {
        assert(false); return false;
    }, err));
    assert(get(save) == "new");
    fs::remove_all(save.string() + ".battery-write-lock");
    const auto directory_target = root / "directory.sav";
    fs::create_directory(directory_target);
    assert(!CommitBatterySave(directory_target, [&](const std::string& tmp, std::string&) {
        return put(tmp, "candidate");
    }, err));
    assert(fs::is_directory(directory_target));
    assert(BatterySlotPath(save, "original.gba", 1) == root / "player.state1");
    assert(BatterySlotPath({}, "original.gba", 2) == "original.state2");
    assert(BatterySlotPath(root / "custom.data", "original.gba", 3) == root / "custom.data.state3");
    fs::remove_all(root);
}
