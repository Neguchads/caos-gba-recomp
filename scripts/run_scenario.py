"""Run local deterministic, mode-aware AriaRecomp acceptance scenarios.

Uses only the pinned runtime's loopback TCP interface. No guest-memory writes,
no uploads, no packaged save fixtures. Each execution gets a private save copy.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import socket
import subprocess
import tempfile
import time
import os

from build_local import ROOT, SHA1, verify_rom, file_digest

# cvaos bc23d849d578c35ae12a5cec4e66549c3021a5be
# include/structs/ewram.h: EwramData, EwramData_unk60, EwramData_unk1325C.
FIELDS = {"mode": 0x02000010, "stage": 0x02000011,
          "area": 0x0200009E, "room": 0x0200009F, "character": 0x02013266}


def validate_scenario(data):
    if not isinstance(data, dict) or set(data) != {"name", "steps"}:
        raise ValueError("Scenario must have name and steps")
    if not isinstance(data["name"], str) or not data["name"].strip():
        raise ValueError("Scenario name required")
    steps = data["steps"]
    if not isinstance(steps, list) or not steps or len(steps) > 10000:
        raise ValueError("Scenario requires 1..10000 steps")
    for step in steps:
        if not isinstance(step, dict) or set(step) - {"frames", "keys", "expect"}:
            raise ValueError("Unknown step fields")
        if type(step.get("frames")) is not int or not 1 <= step["frames"] <= 3600:
            raise ValueError("frames must be 1..3600")
        if type(step.get("keys")) is not int or not 0 <= step["keys"] <= 1023:
            raise ValueError("keys must be an active-low GBA mask (0..1023)")
        expect = step.get("expect", {})
        if not isinstance(expect, dict) or set(expect) - FIELDS.keys():
            raise ValueError("Unknown checkpoint field")
        if any(type(v) is not int or not 0 <= v <= 255 for v in expect.values()):
            raise ValueError("Checkpoint values must be bytes")
    if "mode" not in steps[-1].get("expect", {}):
        raise ValueError("Final checkpoint must assert actual game mode")
    return data


class Client:
    def __init__(self, conn):
        self.conn = conn
        self.reader = conn.makefile("rb")

    def call(self, cmd, *, allow_error=False, **kwargs):
        self.conn.sendall((json.dumps(dict(cmd=cmd, **kwargs)) + "\n").encode())
        line = self.reader.readline(4 * 1024 * 1024)
        if not line.endswith(b"\n"):
            raise RuntimeError(f"Incomplete reply: {cmd}")
        reply = json.loads(line)
        if not isinstance(reply, dict) or type(reply.get("ok")) is not bool or (not allow_error and not reply["ok"]):
            raise RuntimeError(f"Runtime rejected {cmd}")
        return reply

    def close(self):
        self.reader.close()
        self.conn.close()


def read_byte(client, address):
    r = client.call("read_ewram", addr=address, len=1)
    if r.get("ok") is not True or r.get("base") != address or r.get("len") != 1:
        raise RuntimeError("Invalid guest memory reply")
    value = bytes.fromhex(r["data"])
    if len(value) != 1:
        raise RuntimeError("Invalid guest memory length")
    return value[0]


def counters(client):
    # At the pinned GBARecomp revision native_calls counts overlay/healed
    # calls, NOT dispatch into the static AOT corpus. A cold fully-static
    # run must have no overlay calls either.
    r = client.call("misses")
    fields = ("distinct_misses", "interpreted_insns", "healed_native",
              "native_calls", "inflight", "failed")
    for k in fields:
        if type(r.get(k)) is not int or r[k] < 0:
            raise RuntimeError(f"Missing or invalid coverage counter: {k}")
    if r.get("sha1") != SHA1 or r.get("coverage") != "FULLY_STATIC":
        raise RuntimeError("Wrong ROM identity or non-static coverage verdict")
    if any(r[k] for k in fields):
        raise RuntimeError("Static execution gate failed")
    return {k: r[k] for k in fields}


def memory_hash(client, command, base, size):
    digest = hashlib.sha256()
    for offset in range(0, size, 16384):
        count = min(16384, size - offset)
        r = client.call(command, addr=base + offset, len=count)
        if r.get("ok") is not True or r.get("base") != base + offset or r.get("len") != count:
            raise RuntimeError("Invalid region reply")
        raw = bytes.fromhex(r["data"])
        if len(raw) != count:
            raise RuntimeError("Invalid region length")
        digest.update(raw)
    return digest.hexdigest()


def snapshot(client):
    regs = client.call("registers")
    register_names = [f"r{i}" for i in range(16)] + ["cpsr"]
    if any(type(regs.get(k)) is not int for k in register_names):
        raise RuntimeError("Missing CPU register")
    return {"frame": client.call("frame")["frame"],
            "registers": {k: regs[k] for k in register_names},
            "ewram": memory_hash(client, "read_ewram", 0x02000000, 0x40000),
            "iwram": memory_hash(client, "read_iwram", 0x03000000, 0x8000),
            "vram": memory_hash(client, "read_vram", 0x06000000, 0x18000),
            "palette": memory_hash(client, "read_pal", 0x05000000, 1024),
            "oam": memory_hash(client, "read_oam", 0x07000000, 1024)}


def verify_state_roundtrip(client, work):
    # Relative names avoid platform-dependent JSON path escaping and keep
    # every state inside the isolated working directory.
    before = snapshot(client)
    client.call("savestate_save", path="checkpoint.state")
    state = work / "checkpoint.state"
    if not state.is_file() or state.stat().st_size < 16:
        raise RuntimeError("Save state was not created")
    original_hash = file_digest(state)
    def advance():
        moved = client.call("run_frames", n=5, keyinput=1023)
        if moved.get("frame") != before["frame"] + 5 or moved.get("frames") != 5:
            raise RuntimeError("State probe did not advance")
        return snapshot(client)
    after = advance()
    client.call("savestate_load", path="checkpoint.state")
    if snapshot(client) != before:
        raise RuntimeError("State restoration changed observed CPU or memory")
    client.call("savestate_save", path="roundtrip.state")
    roundtrip = work / "roundtrip.state"
    if not roundtrip.is_file() or file_digest(roundtrip) != original_hash:
        raise RuntimeError("Serialized save-state roundtrip differs")
    if advance() != after:
        raise RuntimeError("Restored state replay differs")
    client.call("savestate_load", path="checkpoint.state")
    if snapshot(client) != before:
        raise RuntimeError("Second state restoration differs")
    (work / "invalid.state").write_bytes(b"INVALID STATE")
    reply = client.call("savestate_load", path="invalid.state", allow_error=True)
    if reply.get("ok") is not False:
        raise RuntimeError("Corrupt state was accepted")
    if snapshot(client) != before:
        raise RuntimeError("Rejected state mutated observed CPU or memory")
    counters(client)
    return {"roundtrip": "passed", "invalid_rejection": "passed",
            "serialized_roundtrip": "passed", "deterministic_replay": "passed",
            "scope": "CPU registers and observed memory regions; not complete hardware state"}


def run_steps(client, data):
    records = []
    for i, step in enumerate(validate_scenario(data)["steps"]):
        previous = client.call("frame")["frame"]
        reply = client.call("run_frames", n=step["frames"], keyinput=step["keys"])
        if (reply.get("ok") is not True or reply.get("frames") != step["frames"]
                or reply.get("frame") != previous + step["frames"]):
            raise RuntimeError(f"Step {i}: frame progress mismatch")
        actual = {name: read_byte(client, addr) for name, addr in FIELDS.items()}
        for name, expected in step.get("expect", {}).items():
            if actual[name] != expected:
                raise RuntimeError(f"Step {i}: {name} expected {expected}, observed {actual[name]}")
        records.append({"step": i, "frame": reply["frame"], "observed": actual,
                        "native": counters(client)})
    return records


def run_once(exe, rom, data, fixture, verify_state=False):
    with tempfile.TemporaryDirectory(prefix="caos-scenario-") as td:
        work = Path(td)
        local_exe = work / exe.name
        shutil.copy2(exe, local_exe)
        for dep in exe.parent.glob("*.dll"):
            shutil.copy2(dep, work / dep.name)
        shutil.copy2(ROOT / "game.toml", work / "game.toml")
        save = work / "fixture.sav"
        if fixture:
            shutil.copy2(fixture, save)
        # Allocate an unused loopback port; runtime binds loopback only.
        with socket.socket() as probe:
            probe.bind(("127.0.0.1", 0))
            port = probe.getsockname()[1]
        with (work / "runtime.log").open("wb") as log:
            proc = subprocess.Popen([str(local_exe), "--rom", str(rom), "--no-window",
                                     "--tcp", str(port), "--save-path", str(save)],
                                    cwd=work, stdout=log, stderr=subprocess.STDOUT,
                                    env={**os.environ, "GBARECOMP_SELFHEAL_RECOMPILE": "0"})
            client = None
            try:
                for _ in range(200):
                    if proc.poll() is not None:
                        raise RuntimeError("Runtime exited before debugger connection")
                    try:
                        conn = socket.create_connection(("127.0.0.1", port), timeout=1)
                        conn.settimeout(120)
                        client = Client(conn)
                        break
                    except OSError:
                        time.sleep(0.1)
                if client is None:
                    raise RuntimeError("Debugger connection timeout")
                if client.call("ping").get("ok") is not True:
                    raise RuntimeError("Debugger ping failed")
                if client.call("run_status").get("parked") is not True:
                    raise RuntimeError("Runtime was not parked")
                records = run_steps(client, data)
                state = verify_state_roundtrip(client, work) if verify_state else None
                return {"checkpoints": records, "state": state}
            finally:
                if client:
                    try:
                        client.call("quit")
                    except (OSError, RuntimeError, ValueError):
                        pass
                    client.close()
                if proc.poll() is None:
                    proc.terminate()
                    try:
                        proc.wait(timeout=5)
                    except subprocess.TimeoutExpired:
                        proc.kill()
                        proc.wait()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", required=True, type=Path)
    parser.add_argument("--rom", required=True, type=Path)
    parser.add_argument("--scenario", required=True, type=Path)
    parser.add_argument("--save-fixture", type=Path)
    parser.add_argument("--report", required=True, type=Path)
    parser.add_argument("--verify-state", action="store_true")
    args = parser.parse_args()
    exe = args.exe.resolve(strict=True)
    rom = args.rom.resolve(strict=True)
    verify_rom(rom)
    scenario = validate_scenario(json.loads(args.scenario.read_text()))
    fixture = args.save_fixture.resolve(strict=True) if args.save_fixture else None
    if fixture and (not fixture.is_file() or fixture.stat().st_size != 32768):
        raise ValueError("Expected local 32 KiB SRAM fixture")
    if args.report.exists():
        raise ValueError("Refusing to overwrite existing evidence report")
    first = run_once(exe, rom, scenario, fixture, args.verify_state)
    second = run_once(exe, rom, scenario, fixture, args.verify_state)
    # Compare actual frame/mode/character/room observations, not wall time.
    def observations(records):
        return [(r["frame"], r["observed"]) for r in records]
    if observations(first["checkpoints"]) != observations(second["checkpoints"]) or first["state"] != second["state"]:
        raise RuntimeError("Scenario replay observations differ")
    result = {"scenario": scenario["name"], "scenario_sha256": hashlib.sha256(args.scenario.read_bytes()).hexdigest(),
              "executable_sha256": hashlib.sha256(exe.read_bytes()).hexdigest(),
              "fixture_sha256": hashlib.sha256(fixture.read_bytes()).hexdigest() if fixture else None,
              "result": "passed", "replayed": True, "checkpoints": first["checkpoints"],
              "state": first["state"], "rom_sha1": SHA1,
              "scope": "observed checkpoints only; not full-game or hardware parity"}
    with args.report.open("x", encoding="utf-8") as out:
        json.dump(result, out, indent=2)
        out.write("\n")
    print("Local scenario passed and replay observations matched.")


if __name__ == "__main__":
    main()
