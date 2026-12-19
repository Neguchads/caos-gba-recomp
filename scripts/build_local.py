"""Build AriaRecomp locally; never download or upload game data."""
import argparse
import hashlib
import json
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


def file_digest(path):
    with path.open("rb") as fh:
        return hashlib.file_digest(fh, "sha256").hexdigest()


def generation_key(rom, recompiler, config):
    # Local-only identity: any change to the ROM, tool binary, config or
    # generation arguments invalidates reuse. No remote cache is consulted.
    identity = {"schema": 1, "rom": file_digest(rom), "tool": file_digest(recompiler),
                "config": file_digest(config), "entry": "0x080000C0", "shards": 16}
    return hashlib.sha256(json.dumps(identity, sort_keys=True).encode()).hexdigest()


def corpus_inventory(path):
    require_corpus(path, expected_shards=16)
    files = {}
    for entry in sorted(path.iterdir()):
        if entry.name == ".aot-manifest.json":
            continue
        if entry.is_symlink() or not entry.is_file():
            raise ValueError("Unexpected entry in private AOT cache")
        files[entry.name] = file_digest(entry)
    return files


def cached_corpus(path, key):
    if not path.is_dir() or path.is_symlink():
        return False
    try:
        manifest = path / ".aot-manifest.json"
        if manifest.is_symlink() or not manifest.is_file():
            return False
        if manifest.stat().st_size > 1024 * 1024:
            return False
        return json.loads(manifest.read_text(encoding="utf-8")) == {
            "key": key, "files": corpus_inventory(path)}
    except (OSError, ValueError):
        return False


def generate_corpus(build, rom, recompiler, reuse, config=None):
    config = config or ROOT / "game.toml"
    key = generation_key(rom, recompiler, config)
    cache = build / "private-aot"
    if reuse:
        cache.mkdir(exist_ok=True)
        if cache.is_symlink():
            raise ValueError("Private AOT directory cannot be a symlink")
        target = cache / key
        if cached_corpus(target, key):
            print("Reusing hash-verified local AOT corpus")
            return target
    # Always generate into an empty directory; a failed build never becomes
    # a reusable cache entry. Never delete a user's existing cache.
    corpus = Path(tempfile.mkdtemp(prefix="aot-", dir=build))
    run(recompiler, "--rom", rom, "--config", config,
        "--entry", "0x080000C0", "--codegen-shards", "16", "--out", corpus)
    inventory = corpus_inventory(corpus)
    if reuse:
        (corpus / ".aot-manifest.json").write_text(
            json.dumps({"key": key, "files": inventory}, sort_keys=True) + "\n", encoding="utf-8")
        # A corrupt or competing entry is left untouched for diagnosis.
        if not target.exists() and not target.is_symlink():
            try:
                corpus.rename(target)
                return target
            except OSError:
                pass
    return corpus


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
    parser.add_argument("--reuse-aot", action="store_true", help="Reuse hash-verified AOT sources in the private build directory")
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
        # Configure the compiler against an empty placeholder, then select
        # a fresh or independently hash-verified corpus after tool build.
        placeholder = build / "no-aot"
        if placeholder.exists() and (not placeholder.is_dir() or placeholder.is_symlink() or any(placeholder.iterdir())):
            raise ValueError("Expected an empty no-aot directory")
        placeholder.mkdir(exist_ok=True)
        configure = ["cmake", "-S", ROOT, "-B", build, "-DARIA_HOST_TESTS_ONLY=OFF",
                     f"-DCMAKE_BUILD_TYPE={args.config}", f"-DARIA_RECOMP_DIR={placeholder}",
                     "-DGBARECOMP_ENABLE_MODS=OFF", "-DGBARECOMP_SELFHEAL_RECOMPILE_DEFAULT=OFF"]
        if args.generator:
            configure += ["-G", args.generator]
        run(*configure, "-DARIA_REQUIRE_GAME=OFF")
        run("cmake", "--build", build, "--config", args.config, "--target",
            "gba_recompile", "--parallel", args.jobs)
        recompiler = executable(build, "gba_recompile", args.config)
        corpus = generate_corpus(build, rom, recompiler, args.reuse_aot)
        configure = [f"-DARIA_RECOMP_DIR={corpus}" if arg == f"-DARIA_RECOMP_DIR={placeholder}" else arg
                     for arg in configure]
        run(*configure, "-DARIA_REQUIRE_GAME=ON")
        run("cmake", "--build", build, "--config", args.config, "--parallel", args.jobs)
        run("ctest", "--test-dir", build, "-C", args.config, "--output-on-failure", "--no-tests=error",
            "-R", "^(RomValidatorTest|ConfigSystemTest|ActionSystemTest|CheatsQolTest|QolSuiteTest|GraphicsSuiteTest|HdBackgroundTest|GuestMemoryTest|MenuHotkeyTest|NativeMenuTest|MenuSearchTest|SaveTransactionTest|AreaCheckpointTest)$")
        for test in ("test_build_local.py", "test_scenario.py", "test_sram_mapping.py", "test_launch_profile.py", "test_launcher_security.py", "test_audio_evidence.py", "test_branch_policy.py"):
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
