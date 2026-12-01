import sys
from pathlib import Path
import unittest
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import run_scenario as runner


class FakeClient:
    def __init__(self, mode=4, native=0):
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
            return {"ok": True, "sha1": runner.SHA1, "coverage": "FULLY_STATIC",
                    "distinct_misses": 0, "interpreted_insns": 0, "healed_native": 0,
                    "native_calls": self.native, "inflight": 0, "failed": 0}
        raise AssertionError(cmd)


class ScenarioTests(unittest.TestCase):
    def scenario(self):
        return {"name": "synthetic test", "steps": [{"frames": 30, "keys": 1023, "expect": {"mode": 4}}]}

    def test_success(self):
        self.assertEqual(runner.run_steps(FakeClient(), self.scenario())[0]["frame"], 30)

    def test_wrong_mode_fails(self):
        with self.assertRaisesRegex(RuntimeError, "mode expected"):
            runner.run_steps(FakeClient(mode=1), self.scenario())

    def test_overlay_calls_fail(self):
        with self.assertRaisesRegex(RuntimeError, "Static execution"):
            runner.run_steps(FakeClient(native=1), self.scenario())

    def test_warm_cache_verdict_fails(self):
        class Warm(FakeClient):
            def call(self, cmd, **args):
                result = super().call(cmd, **args)
                if cmd == "misses":
                    result["coverage"] = "NOT_STATIC"
                return result
        with self.assertRaisesRegex(RuntimeError, "non-static"):
            runner.run_steps(Warm(), self.scenario())

    def test_memory_hash_checks_size(self):
        class Bad(FakeClient):
            def call(self, cmd, **args):
                return {"ok": True, "base": args["addr"], "len": args["len"], "data": "00"}
        with self.assertRaisesRegex(RuntimeError, "region length"):
            runner.memory_hash(Bad(), "read_ewram", 0x02000000, 2)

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


    def test_state_roundtrip_and_replay(self):
        class StateClient(FakeClient):
            def __init__(self, work, corrupt=False, drift=False):
                super().__init__()
                self.work, self.corrupt, self.drift = work, corrupt, drift
                self.advances = 0

            def call(self, cmd, **args):
                if cmd == "savestate_save":
                    payload = b"SYNTHETIC STATE!" + self.frame.to_bytes(4, "little")
                    if self.corrupt and args["path"] == "roundtrip.state":
                        payload += b"unexpected"
                    (self.work / args["path"]).write_bytes(payload)
                    return {"ok": True}
                if cmd == "savestate_load":
                    if args["path"] == "invalid.state":
                        return {"ok": False}
                    self.frame = int.from_bytes((self.work / args["path"]).read_bytes()[-4:], "little")
                    return {"ok": True}
                if cmd == "run_frames":
                    self.advances += 1
                    return super().call(cmd, **args)
                return super().call(cmd, **args)

        def snap(client):
            return {"frame": client.frame,
                    "memory": client.frame + (1 if client.drift and client.frame and client.advances > 1 else 0)}

        for corrupt, drift, error in [(False, False, None), (True, False, "Serialized"),
                                      (False, True, "replay differs")]:
            with tempfile.TemporaryDirectory() as d, patch.object(runner, "snapshot", side_effect=snap):
                work = Path(d)
                client = StateClient(work, corrupt, drift)
                if error:
                    with self.assertRaisesRegex(RuntimeError, error):
                        runner.verify_state_roundtrip(client, work)
                else:
                    result = runner.verify_state_roundtrip(client, work)
                    self.assertEqual(result["serialized_roundtrip"], "passed")
                    self.assertEqual(result["deterministic_replay"], "passed")


if __name__ == "__main__":
    unittest.main()
