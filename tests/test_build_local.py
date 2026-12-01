import importlib.util
from pathlib import Path
import tempfile
import unittest

spec = importlib.util.spec_from_file_location("build_local", Path(__file__).resolve().parents[1] / "scripts/build_local.py")
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class LocalBuildTests(unittest.TestCase):
    def test_rejects_missing_short_and_wrong_identity(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "fixture.gba"
            with self.assertRaises(ValueError):
                module.verify_rom(p)
            p.write_bytes(b"not a rom")
            with self.assertRaises(ValueError):
                module.verify_rom(p)
            p.write_bytes(bytes(module.SIZE))
            with self.assertRaises(ValueError):
                module.verify_rom(p)

    def test_requires_complete_nonempty_corpus(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d)
            for name in ("recompiled_000.cpp", "recompiled.h", "dispatch_table.cpp"):
                with self.assertRaises(ValueError):
                    module.require_corpus(p)
                (p / name).write_text("synthetic")
            module.require_corpus(p)
            with self.assertRaises(ValueError):
                module.require_corpus(p, expected_shards=16)
            (p / "recompiled.h").write_text("")
            with self.assertRaises(ValueError):
                module.require_corpus(p)


if __name__ == "__main__":
    unittest.main()
