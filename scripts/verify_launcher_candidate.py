"""Smoke-test a private Windows candidate without touching its saves or config."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from build_local import ROOT, verify_rom
from package_recomplauncher import validate_manifest


def copy_runtime(candidate, destination):
    """Copy only runtime files into an empty, disposable directory."""
    files = [candidate / name for name in
             ("aria_recomp.exe", "game.toml", "recomplauncher.json")]
    files.extend(candidate.glob("*.dll"))
    for source in files:
        if source.is_symlink() or not source.is_file():
            raise ValueError(f"Missing or unsafe runtime file: {source.name}")
        shutil.copy2(source, destination / source.name)


def verify(candidate, rom):
    if os.name != "nt":
        raise ValueError("This standalone smoke test requires Windows")
    verify_rom(rom)
    meta = json.loads((candidate / "recomplauncher.json").read_text(encoding="utf-8"))
    validate_manifest(meta)
    build = ROOT / ".local-build"
    build.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="launcher-smoke-", dir=build) as temporary:
        stage = Path(temporary)
        copy_runtime(candidate, stage)
        save = stage / "recompdata" / "saves" / "player.sav"
        args = [arg.replace("{input:game}", str(rom))
                .replace("{data}", str(stage / "recompdata"))
                for arg in meta["start"]["args"]]
        env = os.environ.copy()
        system_root = os.environ.get("SystemRoot")
        if not system_root:
            raise ValueError("Windows SystemRoot is unavailable")
        env["PATH"] = str(Path(system_root) / "System32")
        for key in list(env):
            if key.startswith("GBARECOMP_"):
                del env[key]
        process = subprocess.run(
            [str(stage / "aria_recomp.exe"), *args, "--no-window", "--frames", "120"],
            cwd=stage, env=env, capture_output=True, timeout=90)
        if process.returncode:
            raise ValueError(f"Runtime exited with code {process.returncode:#x}")
        if not save.is_file() or save.stat().st_size != 32768:
            raise ValueError("Runtime did not create the expected 32 KiB save")
        return hashlib.sha256((stage / "aria_recomp.exe").read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--candidate", type=Path, required=True)
    parser.add_argument("--rom", type=Path, required=True)
    args = parser.parse_args()
    try:
        digest = verify(args.candidate.resolve(strict=True), args.rom.resolve(strict=True))
    except (OSError, ValueError, subprocess.TimeoutExpired) as exc:
        parser.exit(1, f"Smoke test failed: {exc}\n")
    print(f"PASS: standalone startup and 32 KiB save; executable SHA256 {digest}")


if __name__ == "__main__":
    main()
