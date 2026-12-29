#include "aria_gpu_shader_bytes.hpp"

#include <cassert>
#include <cstdint>
#include <cstring>

int main() {
    using namespace aria::graphics;
    static_assert(sizeof(kAriaGpuDxil) >= 4);
    static_assert(sizeof(kAriaGpuSpirv) >= 4);
    assert(std::memcmp(kAriaGpuDxil, "DXBC", 4) == 0);
    constexpr std::uint8_t spirvMagic[] = {0x03, 0x02, 0x23, 0x07};
    assert(std::memcmp(kAriaGpuSpirv, spirvMagic, sizeof(spirvMagic)) == 0);
    return 0;
}
