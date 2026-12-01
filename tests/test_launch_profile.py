import hashlib
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import launch_profile as lp


class ProfileTests(unittest.TestCase):
    def pack(self, root):
        data = b"HDBG" + struct.pack("<III", 2, 2, 3) + bytes(range(12))
        (root / "background.hdbg").write_bytes(data)
        meta = {"format": 1, "id": "synthetic", "rom_sha1": lp.SHA1,
                "sha256": hashlib.sha256(data).hexdigest(), "kind": "hd-background"}
        (root / "pack.json").write_text(json.dumps(meta))
        return data

    def test_pack_validation_and_namespace(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            data = self.pack(root)
            pack = lp.load_pack(root)
            self.assertEqual(pack[2], data)
            self.assertNotEqual(lp.profile_name("test", pack), lp.profile_name("test", None))
            for invalid in ("../test", "Test", "", "a/b", "a:b"):
                with self.assertRaises(ValueError):
                    lp.profile_name(invalid, pack)
            (root / "background.hdbg").write_bytes(data[:-1])
            with self.assertRaises(ValueError):
                lp.load_pack(root)

    def test_stage_isolates_save_and_pack(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            src = root / "build"
            work = root / "profile"
            src.mkdir()
            work.mkdir()
            exe = src / "aria_recomp"
            exe.write_bytes(b"synthetic executable")
            (src / "game.toml").write_text("synthetic")
            fixture = src / "original.sav"
            fixture.write_bytes(bytes(32768))
            self.pack(root)
            pack = lp.load_pack(root)
            game, save = lp.stage_profile(work, exe, fixture, pack)
            self.assertEqual(game.parent, work)
            self.assertEqual(save.read_bytes(), fixture.read_bytes())
            save.write_bytes(b"changed")
            self.assertEqual(fixture.stat().st_size, 32768)
            self.assertEqual((work / "assets/backgrounds/castle_eclipsed_moon_hd.bin").read_bytes(), pack[2])
            with self.assertRaisesRegex(ValueError, "overwrite"):
                lp.stage_profile(work, exe, fixture, pack)
            self.assertEqual(save.read_bytes(), b"changed")

    def test_session_lock(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            with lp.locked_profile(root, "profile-test-original") as work:
                self.assertTrue((work / ".session-lock").is_dir())
                with self.assertRaises(FileExistsError):
                    with lp.locked_profile(root, work.name):
                        pass
            self.assertFalse((work / ".session-lock").exists())


if __name__ == "__main__":
    unittest.main()
