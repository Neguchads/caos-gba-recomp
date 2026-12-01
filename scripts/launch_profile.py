"""Launch a private isolated player profile or a disposable playtest.

No ROM-derived files are uploaded, no external mod code is executed.
"""
import argparse
from contextlib import contextmanager
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile
import os
import sys

from build_local import ROOT, SHA1, verify_rom

MAX_BACKGROUND = 16 + 4096 * 4096 * 3
SAFE_ID = re.compile(r"[a-z0-9][a-z0-9_-]{0,47}\Z")


def digest(data):
    return hashlib.sha256(data).hexdigest()


def load_pack(folder):
    """Data-only, one local HDBG background; reject arbitrary paths/code."""
    folder = folder.resolve(strict=True)
    manifest = folder / "pack.json"
    asset = folder / "background.hdbg"
    if any(p.is_symlink() or not p.is_file() for p in (manifest, asset)):
        raise ValueError("Pack must contain regular pack.json and background.hdbg files")
    if manifest.stat().st_size > 16384 or asset.stat().st_size > MAX_BACKGROUND:
        raise ValueError("Pack exceeds size limit")
    meta = json.loads(manifest.read_text(encoding="utf-8"))
    if (not isinstance(meta, dict) or set(meta) != {"format", "id", "rom_sha1", "sha256", "kind"}
            or type(meta["format"]) is not int or meta["format"] != 1
            or not isinstance(meta["id"], str) or not SAFE_ID.fullmatch(meta["id"])
            or meta["rom_sha1"] != SHA1 or meta["kind"] != "hd-background"):
        raise ValueError("Invalid or incompatible asset pack manifest")
    data = asset.read_bytes()
    if len(data) < 16 or data[:4] != b"HDBG":
        raise ValueError("Expected HDBG RGB header")
    width, height, channels = struct.unpack_from("<III", data, 4)
    if not 1 <= width <= 4096 or not 1 <= height <= 4096 or channels != 3 or len(data) != 16 + width * height * 3:
        raise ValueError("Invalid HDBG geometry")
    sha = digest(data)
    if meta["sha256"] != sha:
        raise ValueError("Asset pack hash mismatch")
    return meta["id"], sha, data


def profile_name(name, pack):
    if not SAFE_ID.fullmatch(name):
        raise ValueError("Profile ID must be lowercase ASCII letters, digits, dash or underscore")
    return "profile-" + name + ("-pack-" + pack[1][:16] if pack else "-original")


def atomic_copy(source, target):
    if source.is_symlink() or not source.is_file() or target.is_symlink():
        raise ValueError("Profile staging requires regular source and destination files")
    with tempfile.NamedTemporaryFile(dir=target.parent, prefix=".stage-", delete=False) as out:
        staged = Path(out.name)
        try:
            with source.open("rb") as inp:
                shutil.copyfileobj(inp, out)
            out.close()
            shutil.copymode(source, staged)
            os.replace(staged, target)
        finally:
            staged.unlink(missing_ok=True)


def stage_profile(work, exe, fixture, pack):
    # Reject symlinks in the controlled directory; never follow a profile
    # symlink into an original save directory.
    if work.is_symlink() or any(p.is_symlink() for p in work.rglob("*")):
        raise ValueError("Profile directory contains a symlink")
    game = work / exe.name
    atomic_copy(exe, game)
    atomic_copy(exe.parent / "game.toml", work / "game.toml")
    for dll in exe.parent.glob("*.dll"):
        atomic_copy(dll, work / dll.name)
    save = work / "player.sav"
    if fixture:
        if save.exists():
            raise ValueError("Refusing to overwrite an existing profile save")
        if fixture.is_symlink() or not fixture.is_file() or fixture.stat().st_size != 32768:
            raise ValueError("Expected a private 32 KiB SRAM fixture")
        # The cooperating session lock excludes other wrapper writers.
        # Stage and atomically replace only the absent destination.
        atomic_copy(fixture, save)
    if pack:
        asset = work / "assets/backgrounds/castle_eclipsed_moon_hd.bin"
        asset.parent.mkdir(parents=True, exist_ok=True)
        if asset.exists() and (not asset.is_file() or asset.stat().st_size != len(pack[2])
                               or digest(asset.read_bytes()) != pack[1]):
            raise ValueError("Existing profile background differs from selected pack")
        if not asset.exists():
            with asset.open("xb") as out:
                out.write(pack[2])
    return game, save


@contextmanager
def locked_profile(root, name):
    root.mkdir(parents=True, exist_ok=True)
    work = root / name
    if work.is_symlink():
        raise ValueError("Profile directory cannot be a symlink")
    work.mkdir(exist_ok=True)
    lock = work / ".session-lock"
    lock.mkdir()  # exclusive, stale lock requires explicit manual recovery
    try:
        yield work
    finally:
        lock.rmdir()


def play(work, exe, rom, fixture, pack, dev_checkpoints=False, audio_probe=False):
    game, save = stage_profile(work, exe, fixture, pack)
    print(f"Local profile: {work}")
    if pack:
        print("Background pack staged; enable HD atmospheric background in F1.")
    return subprocess.run([str(game), "--rom", str(rom), "--save-path", str(save)],
                          cwd=work, check=False, env={**os.environ, "ARIA_DEV_CHECKPOINTS": "1" if dev_checkpoints else "0", "GBARECOMP_AUDIO_PROBE": "1" if audio_probe else "0"}).returncode


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", required=True, type=Path)
    parser.add_argument("--rom", required=True, type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--profile")
    mode.add_argument("--disposable", action="store_true")
    parser.add_argument("--root", type=Path, default=ROOT / ".local-profiles")
    parser.add_argument("--import-save", type=Path)
    parser.add_argument("--asset-pack", type=Path)
    parser.add_argument("--audio-probe", action="store_true", help="Enable host audio evidence counters")
    parser.add_argument("--dev-checkpoints", action="store_true", help="Enable experimental local area checkpoints in the isolated profile")
    args = parser.parse_args()
    try:
        exe = args.exe.resolve(strict=True)
        rom = args.rom.resolve(strict=True)
        verify_rom(rom)
        if not exe.is_file():
            raise ValueError("Expected a built game executable")
        fixture = args.import_save.absolute() if args.import_save else None
        pack = load_pack(args.asset_pack) if args.asset_pack else None
        if args.disposable:
            with tempfile.TemporaryDirectory(prefix="caos-playtest-") as td:
                return play(Path(td), exe, rom, fixture, pack, args.dev_checkpoints, args.audio_probe)
        with locked_profile(args.root.resolve(), profile_name(args.profile, pack)) as work:
            return play(work, exe, rom, fixture, pack, args.dev_checkpoints, args.audio_probe)
    except (OSError, ValueError) as error:
        print(f"Profile launch refused: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
