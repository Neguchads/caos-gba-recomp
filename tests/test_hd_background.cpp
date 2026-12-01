#include "graphics/hd_background_system.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstdint>

int main() {
    namespace fs = std::filesystem;
    const fs::path dir = "test_hd_background_fixture";
    fs::create_directories(dir / "assets/backgrounds");
    const auto path = dir / "assets/backgrounds/castle_eclipsed_moon_hd.bin";
    auto write = [&](uint32_t w, uint32_t h, uint32_t channels, size_t payload) {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out.write("HDBG", 4);
        for (uint32_t n : {w, h, channels}) {
            for (unsigned shift = 0; shift < 32; shift += 8)
                out.put(static_cast<char>((n >> shift) & 255));
        }
        for (size_t i = 0; i < payload; ++i) out.put(char(100));
    };
    auto& system = aria::graphics::HdBackgroundSystem::Get();
    assert(!system.IsLoaded());
    write(0xffffffffu, 4096, 3, 0);
    assert(!system.LoadBackgroundAssets(dir.string()));
    write(2, 2, 4, 16);
    assert(!system.LoadBackgroundAssets(dir.string()));
    write(2, 2, 3, 11);
    assert(!system.LoadBackgroundAssets(dir.string()));
    write(2, 2, 3, 13);
    assert(!system.LoadBackgroundAssets(dir.string()));
    write(2, 2, 3, 12);
    assert(system.LoadBackgroundAssets(dir.string()));
    assert(system.IsLoaded());
    std::vector<uint8_t> frame(284 * 160 * 3, 42);
    system.CompositeToFramebuffer(frame.data(), 284, 160, nullptr, 0, 0, true, false);
    for (int y = 0; y < 160; ++y) {
        for (int x = 0; x < 284; ++x) {
            for (int c = 0; c < 3; ++c)
                assert(frame[(y * 284 + x) * 3 + c] == (x < 22 ? 100 : 42));
        }
    }
    std::fill(frame.begin(), frame.end(), 42);
    system.CompositeToFramebuffer(frame.data(), 284, 160, nullptr, 0, 0, false, false);
    for (auto value : frame) assert(value == 42);
    fs::remove_all(dir);
}
