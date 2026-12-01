import importlib.util
from pathlib import Path
import tempfile
import json
from unittest.mock import patch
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


    def test_cache_key_changes_for_tool_or_config(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d)
            rom, tool, config = (p / n for n in ("rom", "tool", "config"))
            for file in (rom, tool, config):
                file.write_bytes(b"first")
            key = module.generation_key(rom, tool, config)
            tool.write_bytes(b"second")
            self.assertNotEqual(key, module.generation_key(rom, tool, config))
            tool.write_bytes(b"first")
            config.write_bytes(b"second")
            self.assertNotEqual(key, module.generation_key(rom, tool, config))

    def test_cache_reuse_and_corruption(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d)
            rom, tool, config = (p / n for n in ("rom", "tool", "config"))
            for file in (rom, tool, config):
                file.write_bytes(b"synthetic")

            def generate(*args):
                out = Path(args[-1])
                for i in range(16):
                    (out / f"recompiled_{i}.cpp").write_text("synthetic")
                for name in ("recompiled.h", "dispatch_table.cpp"):
                    (out / name).write_text("synthetic")

            with patch.object(module, "run", side_effect=generate) as run:
                first = module.generate_corpus(p, rom, tool, True, config)
                self.assertEqual(first, module.generate_corpus(p, rom, tool, True, config))
                self.assertEqual(run.call_count, 1)
                (first / "recompiled_0.cpp").write_text("corrupt")
                second = module.generate_corpus(p, rom, tool, True, config)
                self.assertNotEqual(first, second)
                self.assertEqual(run.call_count, 2)
                self.assertEqual((first / "recompiled_0.cpp").read_text(), "corrupt")

    def test_cache_rejects_unlisted_file(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d)
            for i in range(16):
                (p / f"recompiled_{i}.cpp").write_text("synthetic")
            for n in ("recompiled.h", "dispatch_table.cpp"):
                (p / n).write_text("synthetic")
            (p / ".aot-manifest.json").write_text(json.dumps({"key": "test", "files": module.corpus_inventory(p)}))
            self.assertTrue(module.cached_corpus(p, "test"))
            (p / "unexpected.cpp").write_text("synthetic")
            self.assertFalse(module.cached_corpus(p, "test"))


if __name__ == "__main__":
    unittest.main()
