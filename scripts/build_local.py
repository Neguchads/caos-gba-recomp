"""Build AriaRecomp locally; never download or upload game data."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SIZE = 8 * 1024 * 1024
SHA1 = "abd71fe01ebb201bcc133074db1dd8c5253776c7"
MD5 = "e7470df4d241f73060d14437011b90ce"


def verify_rom(path):
    if not path.is_file() or path.stat().st_size != SIZE:
        raise ValueError("Expected a regular 8 MiB USA v1.0 ROM")
    data = path.read_bytes()
    if hashlib.sha1(data).hexdigest() != SHA1 or hashlib.md5(data).hexdigest() != MD5:
        raise ValueError("Unsupported ROM identity (requires USA v1.0)")


def require_corpus(path, expected_shards=None):
    shards = sorted(path.glob("recompiled_*.cpp"))
    if expected_shards is not None and len(shards) != expected_shards:
        raise ValueError(f"Expected {expected_shards} AOT shards, got {len(shards)}")
    if not shards or any(not p.is_file() or p.stat().st_size == 0 for p in
                         [*shards, path / "recompiled.h", path / "dispatch_table.cpp"]):
        raise ValueError("Recompiler did not emit a complete AOT corpus")


def run(*args):
    subprocess.run([str(a) for a in args], cwd=ROOT, check=True)


def executable(build, name, config):
    names = [name + ".exe", name] if os.name == "nt" else [name]
    for folder in (build / config, build, build / "third_party/gbarecomp" / config,
                   build / "third_party/gbarecomp"):
        for n in names:
            p = folder / n
            if p.is_file():
                return p
    raise FileNotFoundError(f"Built executable not found: {name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", required=True, type=Path)
    parser.add_argument("--build-dir", type=Path, default=ROOT / ".local-build")
    parser.add_argument("--generator", default=None)
    parser.add_argument("--config", choices=["Debug", "Release", "RelWithDebInfo"], default="Release")
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--launch", action="store_true", help="Launch after successful local build")
    parser.add_argument("--save-path", type=Path, help="Optional explicit battery save for --launch")
    args = parser.parse_args()
    try:
        rom = args.rom.resolve(strict=True)
        verify_rom(rom)
        build = args.build_dir.resolve()
        if args.jobs < 1:
            raise ValueError("--jobs must be positive")
        if build == ROOT or build in ROOT.parents:
            raise ValueError("Build directory cannot be the source root or an ancestor")
        if args.save_path and not args.launch:
            raise ValueError("--save-path requires --launch")
        if not shutil.which("git") or not shutil.which("cmake"):
            raise ValueError("Git and CMake must be on PATH")
        run("git", "submodule", "update", "--init", "--recursive")
        build.mkdir(parents=True, exist_ok=True)
        # Use a fresh output directory for each generation; never mix stale shards.
        corpus = Path(tempfile.mkdtemp(prefix="aot-", dir=build))
        configure = ["cmake", "-S", ROOT, "-B", build, "-DARIA_HOST_TESTS_ONLY=OFF",
                     f"-DCMAKE_BUILD_TYPE={args.config}", f"-DARIA_RECOMP_DIR={corpus}",
                     "-DGBARECOMP_ENABLE_MODS=OFF", "-DGBARECOMP_SELFHEAL_RECOMPILE_DEFAULT=OFF"]
        if args.generator:
            configure += ["-G", args.generator]
        run(*configure, "-DARIA_REQUIRE_GAME=OFF")
        run("cmake", "--build", build, "--config", args.config, "--target",
            "gba_recompile", "--parallel", args.jobs)
        recompiler = executable(build, "gba_recompile", args.config)
        run(recompiler, "--rom", rom, "--config", ROOT / "game.toml",
            "--entry", "0x080000C0", "--codegen-shards", "16", "--out", corpus)
        require_corpus(corpus, expected_shards=16)
        run(*configure, "-DARIA_REQUIRE_GAME=ON")
        run("cmake", "--build", build, "--config", args.config, "--parallel", args.jobs)
        run("ctest", "--test-dir", build, "-C", args.config, "--output-on-failure", "--no-tests=error",
            "-R", "^(RomValidatorTest|ConfigSystemTest|ActionSystemTest|CheatsQolTest|QolSuiteTest|GraphicsSuiteTest|HdBackgroundTest|GuestMemoryTest|MenuHotkeyTest|NativeMenuTest)$")
        for test in ("test_build_local.py", "test_scenario.py"):
            run(sys.executable, ROOT / "tests" / test)
        game = executable(build, "aria_recomp", args.config)
        print(f"Local build ready: {game}")
        print("Run it with --rom and your original ROM path. Runtime parity is a separate gate.")
        if args.launch:
            command = [str(game), "--rom", str(rom)]
            if args.save_path:
                command += ["--save-path", str(args.save_path.resolve())]
            subprocess.run(command, cwd=game.parent, check=True)
        return 0
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        print(f"Build failed: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
