#include "core/area_checkpoint.hpp"
#include <array>
#include <cassert>
#include <fstream>
using namespace aria::core;
namespace fs = std::filesystem;
static constexpr auto sha = "abd71fe01ebb201bcc133074db1dd8c5253776c7";
static void u32(std::vector<uint8_t>& v, uint32_t n) {
    for (int i=0;i<4;++i) v.push_back(uint8_t(n >> (8*i)));
}
static std::vector<uint8_t> fixture(int area, int room) {
    std::vector<uint8_t> v{'G','B','A','S'};
    u32(v,2); v.insert(v.end(),sha,sha+40); u32(v,6);
    for (auto tag : {"CPU0","BUS0","IO_0","AUD0","SAV0","PPU0"}) {
        v.insert(v.end(),tag,tag+4);
        bool bus = std::string_view(tag) == "BUS0";
        u32(v,bus ? 256*1024 : 1);
        auto start = v.size();
        v.resize(start + (bus ? 256*1024 : 1));
        if (bus) { v[start+0x10]=4; v[start+0x9e]=uint8_t(area); v[start+0x9f]=uint8_t(room); }
    }
    return v;
}
int main() {
    std::array<uint8_t,256> data{};
    assert(ObserveArea(nullptr,256).area == -1);
    assert(ObserveArea(data.data(),data.size()).area == -1);
    data[0x10]=4; data[0x9e]=7; data[0x9f]=33;
    assert(ObserveArea(data.data(),data.size()).area==7);
    assert(ObserveArea(data.data(),0x9f).area==-1);
    assert(AreaCheckpointPath("player.sav",7)=="player.sav.area-7.state");
    assert(AreaCheckpointPath("player.sav",256).empty());
    auto v=fixture(7,33);
    AreaObservation obs;
    assert(InspectState(v,sha,obs) && obs.area==7 && obs.room==33);
    assert(!InspectState(v,"0000000000000000000000000000000000000000",obs));
    auto bad=v; bad.pop_back(); assert(!InspectState(bad,sha,obs));
    bad=v; bad.push_back(0); assert(!InspectState(bad,sha,obs));
    bad=v; bad[48]=255; assert(!InspectState(bad,sha,obs));
    bad=v; bad[52+8+1+4]=255; bad[52+8+1+5]=255;
    bad[52+8+1+6]=255; bad[52+8+1+7]=255; assert(!InspectState(bad,sha,obs));
    auto root=fs::current_path()/"area-bank-fixture";
    fs::remove_all(root); fs::create_directory(root);
    auto battery=root/"player.sav";
    auto put=[&](int name,int area,int room) {
        auto b=fixture(area,room);
        std::ofstream out(AreaCheckpointPath(battery,name),std::ios::binary);
        out.write(reinterpret_cast<const char*>(b.data()),b.size());
    };
    put(7,7,33); put(19,19,4); put(12,13,5);
    AreaBank bank; bank.Refresh(battery,sha);
    assert(bank.Count()==2 && bank.Has(7) && bank.rooms[7]==33 && !bank.Has(12));
    assert(bank.Next(-1,1)==7 && bank.Next(7,1)==19 && bank.Next(19,1)==7);
    assert(bank.Next(7,-1)==19);
    std::vector<uint8_t> bytes;
    assert(ReadCheckedState(AreaCheckpointPath(battery,7),sha,7,bytes));
    assert(!ReadCheckedState(AreaCheckpointPath(battery,12),sha,12,bytes));
    fs::remove_all(root);
    bank.Refresh(battery,sha); assert(bank.Count()==0 && bank.Next(7,1)==-1);
}
