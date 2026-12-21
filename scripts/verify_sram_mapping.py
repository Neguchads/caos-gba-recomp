"""Verify the live IWRAM SRAM routines after a private headless boot."""
import argparse
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

from build_local import ROOT, verify_rom


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", required=True, type=Path)
    parser.add_argument("--rom", required=True, type=Path)
    args = parser.parse_args()
    exe = args.exe.resolve(strict=True)
    rom = args.rom.resolve(strict=True)
    verify_rom(rom)
    with tempfile.TemporaryDirectory(prefix="sram-check-", dir=exe.parent) as directory:
        work = Path(directory)
        shutil.copy2(ROOT / "game.toml", work / "game.toml")
        env = os.environ.copy()
        env["GBARECOMP_IWRAM_DUMP"] = str(work / "iwram.bin")
        env["GBARECOMP_COVERAGE_JSON"] = str(work / "coverage.json")
        result = subprocess.run(
            [str(exe), "--rom", str(rom), "--no-window", "--frames", "600",
             "--save-path", str(work / "test.sav")],
            cwd=work, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=120)
        if result.returncode or not (work / "iwram.bin").is_file():
            raise RuntimeError(f"Boot or IWRAM dump failed (exit {result.returncode})")
        iwram = (work / "iwram.bin").read_bytes()
        rom_data = rom.read_bytes()
        for name, source, destination, size, pointer in (
            ("verify", 0xD81E4, 0x2140, 0x4C, 0x52D8),
            ("read", 0xD8164, 0x21E0, 0x40, 0x52D4),
        ):
            actual = struct.unpack_from("<I", iwram, pointer)[0]
            if actual != 0x03000000 + destination + 1 or iwram[destination:destination + size] != rom_data[source:source + size]:
                raise RuntimeError(f"{name} SRAM routine or pointer does not match")
            print(f"{name} SRAM routine and pointer match")


if __name__ == "__main__":
    main()
