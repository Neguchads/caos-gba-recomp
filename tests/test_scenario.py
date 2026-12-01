import sys
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import run_scenario as runner


class FakeClient:
    def __init__(self, mode=4, native=12):
        self.frame = 0
        self.mode = mode
        self.native = native

    def call(self, cmd, **args):
        if cmd == "frame":
            return {"ok": True, "frame": self.frame}
        if cmd == "run_frames":
            self.frame += args["n"]
            return {"ok": True, "frames": args["n"], "frame": self.frame}
        if cmd == "read_ewram":
            value = self.mode if args["addr"] == runner.FIELDS["mode"] else 0
            return {"ok": True, "base": args["addr"], "len": 1, "data": f"{value:02x}"}
        if cmd == "misses":
            return {"distinct_misses": 0, "interpreted_insns": 0, "native_calls": self.native}
        raise AssertionError(cmd)


class ScenarioTests(unittest.TestCase):
    def scenario(self):
        return {"name": "synthetic test", "steps": [{"frames": 30, "keys": 1023, "expect": {"mode": 4}}]}

    def test_success(self):
        self.assertEqual(runner.run_steps(FakeClient(), self.scenario())[0]["frame"], 30)

    def test_wrong_mode_fails(self):
        with self.assertRaisesRegex(RuntimeError, "mode expected"):
            runner.run_steps(FakeClient(mode=1), self.scenario())

    def test_zero_native_calls_fails(self):
        with self.assertRaisesRegex(RuntimeError, "No positive"):
            runner.run_steps(FakeClient(native=0), self.scenario())

    def test_missing_mode_fails(self):
        scenario = self.scenario()
        del scenario["steps"][0]["expect"]
        with self.assertRaises(ValueError):
            runner.validate_scenario(scenario)

    def test_missing_counters_fails(self):
        class Missing(FakeClient):
            def call(self, cmd, **args):
                if cmd == "misses":
                    return {}
                return super().call(cmd, **args)
        with self.assertRaisesRegex(RuntimeError, "counter"):
            runner.run_steps(Missing(), self.scenario())


if __name__ == "__main__":
    unittest.main()
