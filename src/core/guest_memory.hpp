#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string_view>

namespace aria::core {
// Return a guest string only when a terminator is present within the mapped
// region and the caller's explicit length limit. No unbounded C-string read.
inline std::optional<std::string_view> ReadGuestCString(
    uint32_t address, uint32_t base, const uint8_t* data, size_t size,
    size_t maxBytes = 512) {
    if (!data || address < base || maxBytes == 0) return std::nullopt;
    const size_t offset = address - base;
    if (offset >= size) return std::nullopt;
    const size_t available = std::min(size - offset, maxBytes);
    const char* start = reinterpret_cast<const char*>(data + offset);
    const auto* end = static_cast<const char*>(std::memchr(start, 0, available));
    if (!end) return std::nullopt;
    return std::string_view(start, static_cast<size_t>(end - start));
}
}
