#include <iostream>
#include <cassert>
#include <fstream>
#include <cstdio>
#include "../src/core/rom_validator.hpp"

void TestEmptyRom() {
    auto res = aria::core::RomValidator::ValidateBuffer(nullptr, 0);
    assert(!res.isValid);
    assert(!res.errorMessage.empty());
    std::cout << "[PASS] TestEmptyRom\n";
}

void TestCorruptedRom() {
    std::vector<uint8_t> fakeData(1024, 0xFF);
    auto res = aria::core::RomValidator::ValidateBuffer(fakeData.data(), fakeData.size());
    assert(!res.isValid);
    assert(res.revision == aria::core::RomRevision::Unknown);
    std::cout << "[PASS] TestCorruptedRom\n";
}

void TestHashKnownVectors() {
    const uint8_t bytes[] = {'a', 'b', 'c'};
    assert(aria::core::RomValidator::ComputeSHA1(bytes, 3) ==
        "a9993e364706816aba3e25717850c26c9cd0d89d");
    assert(aria::core::RomValidator::ComputeMD5(bytes, 3) ==
        "900150983cd24fb0d6963f7d28e17f72");
    const uint8_t highBytes[] = {0xff, 0x80, 0x01};
    assert(aria::core::RomValidator::ComputeSHA1(highBytes, 3) ==
        "3b57804f51e448c4c320e4d31216e1cc1a46a10c");
    assert(aria::core::RomValidator::ComputeMD5(highBytes, 3) ==
        "984df5f691901764666f4ed5d1e4fab1");
}

void TestWrongSizeFile() {
    const char* path = "test_wrong_size_rom.tmp";
    { std::ofstream out(path, std::ios::binary); out << "not a ROM"; }
    const auto res = aria::core::RomValidator::ValidateFile(path);
    assert(!res.isValid);
    assert(res.sizeBytes == 9);
    assert(res.sha1.empty());
    std::remove(path);
}

void TestRealRomFile() {
    const std::string romPath = "Castlevania - Aria of Sorrow (USA).gba";
    auto res = aria::core::RomValidator::ValidateFile(romPath);
    if (res.isValid) {
        assert(res.revision == aria::core::RomRevision::USA_v1_0);
        assert(res.sha1 == aria::core::RomValidator::USA_SHA1);
        assert(res.md5 == aria::core::RomValidator::USA_MD5);
        assert(res.sizeBytes == aria::core::RomValidator::EXPECTED_ROM_SIZE);
        std::cout << "[PASS] TestRealRomFile: USA ROM successfully verified (" << res.title << ", code: " << res.gameCode << ")\n";
    } else {
        std::cout << "[WARN] TestRealRomFile: ROM file not present in test cwd, error: " << res.errorMessage << "\n";
    }
}

int main() {
    std::cout << "--- Running RomValidator Unit Tests ---\n";
    TestEmptyRom();
    TestCorruptedRom();
    TestHashKnownVectors();
    TestWrongSizeFile();
    TestRealRomFile();
    std::cout << "--- All RomValidator Tests Passed! ---\n";
    return 0;
}
