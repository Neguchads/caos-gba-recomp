import json
from pathlib import Path
import sys
import tempfile
import unittest
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import package_recomplauncher as launcher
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


if __name__ == "__main__":
    unittest.main()
