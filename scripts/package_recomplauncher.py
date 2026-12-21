"""Stage a private locally built RecompLauncher folder (never publish it)."""
import argparse
import json
from pathlib import Path
import shutil
import tempfile
import os
import sys

from build_local import ROOT


def validate_manifest(meta):
    if meta["format"] != 1 or meta["repo"] != "Neguchads/caos-gba-recomp":
        raise ValueError("Unexpected manifest identity")
    inp, = meta["inputs"]
    if inp["id"] != "game" or inp["check"]["ids"] != ["A2CE"] or inp["dumps"] != [
            {"name": "USA v1.0", "size": 8388608, "crc32": "35536183"}]:
        raise ValueError("Unexpected ROM identity")
    if meta["start"]["args"] != ["--rom", "{input:game}", "--save-path", "{data}/saves/player.sav"]:
        raise ValueError("Unsafe launcher argument contract")
    if meta["start"]["program"] != ["aria_recomp.exe", "aria_recomp"]:
        raise ValueError("Unexpected player executable")


def package(exe, destination, runtime_dir=None):
    if exe.name not in ("aria_recomp", "aria_recomp.exe") or not exe.is_file() or exe.is_symlink():
        raise ValueError("Expected a local aria_recomp executable")
    if destination.exists() or destination.is_symlink():
        raise ValueError("Refusing to replace an existing installation")
    meta = json.loads((ROOT / "recomplauncher.json").read_text(encoding="utf-8"))
    validate_manifest(meta)
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=".aria-launcher-", dir=destination.parent) as td:
        stage = Path(td) / "player"
        stage.mkdir()
        shutil.copy2(exe, stage / exe.name)
        # DLLs are selected from the user's trusted local build directory.
        for dll in exe.parent.glob("*.dll"):
            if dll.is_symlink() or not dll.is_file():
                raise ValueError("Unexpected DLL entry")
            shutil.copy2(dll, stage / dll.name)
        # MSYS2's SDL2 compatibility DLL loads SDL3 dynamically. It does
        # not appear in the executable's PE import table.
        sdl2 = stage / "SDL2.dll"
        if sdl2.is_file() and b"sdl3.dll" in sdl2.read_bytes().lower():
            runtime = Path(runtime_dir or os.environ.get("GBA_MINGW_BIN") or exe.parent)
            required = ["SDL3.dll"]
            sdl3 = runtime / "SDL3.dll"
            if not sdl3.is_file():
                raise ValueError("SDL2 compatibility layer requires SDL3.dll; supply --runtime-dir")
            if b"libiconv-2.dll" in sdl3.read_bytes().lower():
                required.append("libiconv-2.dll")
            for name in required:
                source = runtime / name
                if source.is_symlink() or not source.is_file():
                    raise ValueError(f"Missing or unsafe runtime dependency: {name}")
                if not (stage / name).exists():
                    shutil.copy2(source, stage / name)
            licenses = runtime.parent / "share" / "licenses"
            for component in ("sdl2-compat", "SDL3", "libiconv"):
                source = licenses / component
                if source.is_dir():
                    shutil.copytree(source, stage / "licenses" / component)
        shutil.copy2(ROOT / "game.toml", stage / "game.toml")
        shutil.copy2(ROOT / "recomplauncher.json", stage / "recomplauncher.json")
        if destination.exists():
            raise ValueError("Destination appeared during staging")
        stage.rename(destination)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--exe", type=Path, required=True)
    p.add_argument("--output", type=Path, default=ROOT / ".local-launcher")
    p.add_argument("--runtime-dir", type=Path, help="Trusted local SDL compatibility runtime directory")
    args = p.parse_args()
    try:
        package(args.exe.absolute(), args.output.absolute(), args.runtime_dir)
        print("Private local build staged. Use RecompLauncher > Add a build.")
        print("Contains locally recompiled game code: do not distribute.")
        return 0
    except (OSError, ValueError, KeyError) as e:
        print(f"Packaging refused: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
