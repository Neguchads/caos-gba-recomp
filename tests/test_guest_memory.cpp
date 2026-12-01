#include "core/guest_memory.hpp"
#include <cassert>
#include <array>
using aria::core::ReadGuestCString;
int main() {
    const std::array<uint8_t, 6> bytes{'A','B',0,'C','D','E'};
    auto view = ReadGuestCString(0x02000000, 0x02000000, bytes.data(), bytes.size());
    assert(view && *view == "AB");
    assert(!ReadGuestCString(0x02000003, 0x02000000, bytes.data(), bytes.size()));
    assert(!ReadGuestCString(0x02000006, 0x02000000, bytes.data(), bytes.size()));
    assert(!ReadGuestCString(0x01ffffff, 0x02000000, bytes.data(), bytes.size()));
    assert(!ReadGuestCString(0x02000000, 0x02000000, bytes.data(), bytes.size(), 2));
    assert(!ReadGuestCString(0x02000000, 0x02000000, nullptr, 6));
    assert(ReadGuestCString(0x02000002, 0x02000000, bytes.data(), bytes.size())->empty());
}
