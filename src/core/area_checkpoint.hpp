#pragma once
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <fstream>
#include <vector>
#include <array>
#include <algorithm>
#include <cstring>
namespace aria::core {
// Source: cvaos bc23d849 include/structs/ewram.h, constants/main.h.
// A checkpoint restores the entire machine, not a native room transition.
struct AreaObservation { int area = -1; int room = -1; };
inline AreaObservation ObserveArea(const uint8_t* ewram, size_t size) {
    if (!ewram || size <= 0x9f || ewram[0x10] != 4) return {};
    return {ewram[0x9e], ewram[0x9f]};
}
inline std::filesystem::path AreaCheckpointPath(const std::filesystem::path& battery, int area) {
    if (battery.empty() || area < 0 || area > 255) return {};
    auto path = battery;
    path += ".area-" + std::to_string(area) + ".state";
    return path;
}

// Pinned GBARecomp snapshot.cpp: GBAS, version, ROM SHA1, section count,
// then little-endian FourCC + length + payload. BUS0 starts with 256 KiB
// EWRAM (gba_bus.cpp). This is structural preflight, not authentication or
// a proof of every device payload. Only load locally trusted states.
constexpr size_t kMaxLocalStateBytes = 16u * 1024u * 1024u;
inline uint32_t StateU32(const uint8_t* p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) |
        (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}
inline bool ReadLocalState(const std::filesystem::path& path, std::vector<uint8_t>& out) {
    namespace fs = std::filesystem;
    std::error_code ec;
    if (path.empty() || fs::is_symlink(path, ec) || ec ||
        !fs::is_regular_file(path, ec) || ec) return false;
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    const auto size = in.tellg();
    if (!in || size < 52 || size > static_cast<std::streamoff>(kMaxLocalStateBytes)) return false;
    std::vector<uint8_t> candidate(static_cast<size_t>(size));
    in.seekg(0);
    if (!in.read(reinterpret_cast<char*>(candidate.data()), size)) return false;
    out = std::move(candidate);
    return true;
}
inline bool InspectState(const std::vector<uint8_t>& data, std::string_view sha1,
                         AreaObservation& location) {
    location = {};
    if (data.size() < 52 || data.size() > kMaxLocalStateBytes ||
        sha1.size() != 40 || std::memcmp(data.data(), "GBAS", 4) != 0 ||
        (StateU32(data.data() + 4) != 1 && StateU32(data.data() + 4) != 2) ||
        std::memcmp(data.data() + 8, sha1.data(), 40) != 0) return false;
    const auto count = StateU32(data.data() + 48);
    if (count < 6 || count > 32) return false;
    std::array<uint32_t, 32> tags{};
    size_t cursor = 52;
    unsigned required = 0;
    AreaObservation candidate{};
    for (uint32_t i = 0; i < count; ++i) {
        if (data.size() - cursor < 8) return false;
        const auto* header = data.data() + cursor;
        const auto tag = StateU32(header), len = StateU32(header + 4);
        cursor += 8;
        if (len == 0 || len > data.size() - cursor ||
            std::find(tags.begin(), tags.begin() + i, tag) != tags.begin() + i) return false;
        tags[i] = tag;
        if (std::memcmp(header, "BUS0", 4) == 0) {
            if (len < 256u * 1024u) return false;
            candidate = ObserveArea(data.data() + cursor, len);
            required |= 1;
        } else if (std::memcmp(header, "CPU0", 4) == 0) required |= 2;
        else if (std::memcmp(header, "IO_0", 4) == 0) required |= 4;
        else if (std::memcmp(header, "AUD0", 4) == 0) required |= 8;
        else if (std::memcmp(header, "SAV0", 4) == 0) required |= 16;
        else if (std::memcmp(header, "PPU0", 4) == 0) required |= 32;
        cursor += len;
    }
    if (cursor != data.size() || required != 63) return false;
    location = candidate;
    return true;
}
inline bool ReadCheckedState(const std::filesystem::path& path, std::string_view sha1,
                             int expected_area, std::vector<uint8_t>& bytes) {
    AreaObservation location;
    return ReadLocalState(path, bytes) && InspectState(bytes, sha1, location) &&
        (expected_area < 0 || location.area == expected_area);
}
struct AreaBank {
    std::array<int, 256> rooms{};
    AreaBank() { rooms.fill(-1); }
    bool Has(int area) const {
        return area >= 0 && area < 256 && rooms[static_cast<size_t>(area)] >= 0;
    }
    int Count() const {
        return static_cast<int>(std::count_if(rooms.begin(), rooms.end(), [](int r){ return r >= 0; }));
    }
    int Next(int current, int direction) const {
        if (Count() == 0) return -1;
        current = current >= 0 && current < 256 ? current : (direction < 0 ? 0 : 255);
        for (int i = 1; i <= 256; ++i) {
            int next = (current + (direction < 0 ? -i : i) + 256) % 256;
            if (Has(next)) return next;
        }
        return -1;
    }
    void Refresh(const std::filesystem::path& battery, std::string_view sha1) {
        rooms.fill(-1);
        for (int area = 0; area < 256; ++area) {
            std::vector<uint8_t> bytes;
            AreaObservation location;
            if (ReadLocalState(AreaCheckpointPath(battery, area), bytes) &&
                InspectState(bytes, sha1, location) && location.area == area)
                rooms[static_cast<size_t>(area)] = location.room;
        }
    }
};
}
