#pragma once
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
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
}
