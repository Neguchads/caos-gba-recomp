#include "core/area_checkpoint.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace aria::core;
    std::array<uint8_t, 256> data{};
    assert(ObserveArea(nullptr, 256).area == -1);
    assert(ObserveArea(data.data(), data.size()).area == -1);
    data[0x10] = 4; data[0x9e] = 7; data[0x9f] = 33;
    assert(ObserveArea(data.data(), data.size()).area == 7);
    assert(ObserveArea(data.data(), data.size()).room == 33);
    assert(ObserveArea(data.data(), 0x9f).area == -1);
    assert(AreaCheckpointPath("player.sav", 7) == "player.sav.area-7.state");
    assert(AreaCheckpointPath("player.sav", 256).empty());
    assert(AreaCheckpointPath({}, 0).empty());
}
