import json
from pathlib import Path
import sys
import tempfile
import unittest
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import package_recomplauncher as launcher
import verify_launcher_candidate as smoke
import audit_repository as security


class LauncherSecurityTests(unittest.TestCase):
    def test_manifest(self):
        launcher.validate_manifest(json.loads((launcher.ROOT / "recomplauncher.json").read_text()))
    def test_private_stage(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            exe = root / "aria_recomp.exe"
            exe.write_bytes(b"synthetic")
            (root / "private.gba").write_bytes(b"synthetic")
            (root / "private.sav").write_bytes(b"synthetic")
            dest = root / "stage"
            launcher.package(exe, dest)
            self.assertEqual({p.name for p in dest.iterdir()},
                             {"aria_recomp.exe", "game.toml", "recomplauncher.json"})
            with self.assertRaises(ValueError):
                launcher.package(exe, dest)
    def test_policy_rejects(self):
        path = ".github/workflows/test.yml"
        self.assertEqual(len(security.audit(["private.gba", path], lambda _: "uses: x/y@main")), 2)
        self.assertFalse(security.audit([path], lambda _: "uses: x/y@" + "a"*40))
        self.assertTrue(security.audit([path], lambda _: "pull_request_target:"))

    def test_sdl_compat_runtime_is_staged(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            build, runtime = root / "build", root / "runtime"
            build.mkdir()
            runtime.mkdir()
            exe = build / "aria_recomp.exe"
            exe.write_bytes(b"synthetic")
            (build / "SDL2.dll").write_bytes(b"SDL3.dll")
            (runtime / "SDL3.dll").write_bytes(b"libiconv-2.dll")
            with self.assertRaises(ValueError):
                launcher.package(exe, root / "incomplete", runtime)
            self.assertFalse((root / "incomplete").exists())
            (runtime / "libiconv-2.dll").write_bytes(b"synthetic")
            launcher.package(exe, root / "complete", runtime)
            self.assertTrue((root / "complete" / "SDL3.dll").is_file())
            self.assertTrue((root / "complete" / "libiconv-2.dll").is_file())

    def test_smoke_copy_excludes_user_data(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            candidate, isolated = root / "candidate", root / "isolated"
            candidate.mkdir()
            isolated.mkdir()
            for name in ("aria_recomp.exe", "game.toml", "recomplauncher.json",
                         "SDL2.dll", "player.sav", "aria_config.ini"):
                (candidate / name).write_bytes(b"synthetic")
            smoke.copy_runtime(candidate, isolated)
            self.assertEqual({p.name for p in isolated.iterdir()},
                             {"aria_recomp.exe", "game.toml", "recomplauncher.json", "SDL2.dll"})


if __name__ == "__main__":
    unittest.main()
