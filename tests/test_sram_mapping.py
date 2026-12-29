"""Guard the ROM to IWRAM SRAM routines used by the pinned USA revision."""
from pathlib import Path
import tomllib
import unittest


class SramMappingTests(unittest.TestCase):
    def test_read_and_verify_copies_match_their_thumb_entries(self):
        config = tomllib.loads((Path(__file__).resolve().parents[1] / "game.toml").read_text(encoding="utf-8"))
        copies = {entry["name"]: entry for entry in config["code_copy"]}
        functions = {entry["name"]: entry for entry in config["extra_func"]}
        expected = {
            "verifySramFast": (0x080D81E4, 0x03002140, 0x4C),
            "readSramFast": (0x080D8164, 0x030021E0, 0x40),
        }
        for name, (source, destination, size) in expected.items():
            with self.subTest(name=name):
                copy = copies[name + "_Work"]
                self.assertEqual((copy["source_start"], copy["runtime_start"], copy["size"]),
                                 (source, destination, size))
                function = functions[name + "_iwram"]
                self.assertEqual((function["addr"], function["mode"]), (destination, "thumb"))
        self.assertEqual(functions["readSramFast_loop_iwram"]["addr"], 0x03002204)


if __name__ == "__main__":
    unittest.main()
