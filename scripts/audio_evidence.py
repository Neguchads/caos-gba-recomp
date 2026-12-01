"""Summarize the pinned GBARecomp host audio probe without collecting PCM.

Reports host transport observations, not acoustic/game fidelity. No uploads.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys

DIRECT = re.compile(
    r"\[gba-audio-probe\] direct pushes=(\d+) audio=([\d.]+)s "
    r"queue=([\d.]+)ms min=([\d.]+)ms max=([\d.]+)ms underrun=(\d+) "
    r"block_nonzero=(\d+)/(\d+) rms=([\d.]+) peak=(\d+)$")
BRIDGE = re.compile(
    r"\[gba-audio-probe\] pushes=(\d+) audio=([\d.]+)s bridge_underrun=(\d+)\([\d.]+/s\) "
    r"stretch=([\d.]+)ms\(ev=(\d+)\) overflow_drops=(\d+) fill_ms=([\d.]+) "
    r"corr=([+-][\d.]+)% trim_events=(\d+) trimmed_frames=(\d+) "
    r"gt_compile=([\d.]+)ms\(\+([\d.]+)ms\)$")


def summarize(lines):
    mode = None
    rows = []
    for line in lines:
        if "[gba-audio-probe]" not in line:
            continue
        message = line[line.index("[gba-audio-probe]"):].strip()
        direct = DIRECT.fullmatch(message)
        bridge = BRIDGE.fullmatch(message)
        if direct:
            kind = "direct"
            pushes, audio, queued, minimum, maximum, underruns, nonzero, total, rms, peak = direct.groups()
            row = dict(pushes=int(pushes), audio_seconds=float(audio), fill_ms=float(queued),
                       underruns=int(underruns), min_ms=float(minimum), max_ms=float(maximum),
                       nonzero=int(nonzero), total=int(total), rms=float(rms), peak=int(peak))
            if row["nonzero"] > row["total"] or row["total"] == 0 or row["peak"] > 32768:
                raise ValueError("Invalid direct audio probe values")
        elif bridge:
            kind = "bridge"
            pushes, audio, underruns, stretch, stretch_events, drops, fill, correction, trims, trimmed, compile_ms, compile_delta = bridge.groups()
            row = dict(pushes=int(pushes), audio_seconds=float(audio), underruns=int(underruns),
                       stretch_ms=float(stretch), stretch_events=int(stretch_events),
                       overflow_drops=int(drops), fill_ms=float(fill), correction_percent=float(correction),
                       trim_events=int(trims), trimmed_frames=int(trimmed),
                       compile_ms=float(compile_ms), compile_delta_ms=float(compile_delta))
        else:
            raise ValueError("Unrecognized audio probe record; check pinned engine version")
        if mode and mode != kind:
            raise ValueError("Mixed audio transports; use a single process log")
        mode = kind
        if row["pushes"] <= 0 or row["audio_seconds"] <= 0:
            raise ValueError("Invalid audio duration or producer count")
        if rows and (row["pushes"] <= rows[-1]["pushes"] or row["audio_seconds"] < rows[-1]["audio_seconds"]
                     or row["underruns"] < rows[-1]["underruns"]):
            raise ValueError("Non-monotonic probe counters; use a single process log")
        if rows and kind == "bridge" and any(row[k] < rows[-1][k] for k in
                ("stretch_events", "overflow_drops", "trim_events", "trimmed_frames")):
            raise ValueError("Non-monotonic bridge counters")
        rows.append(row)
    if len(rows) < 2:
        raise ValueError("Insufficient audio probe windows (at least two required)")
    first, last = rows[0], rows[-1]
    elapsed = last["audio_seconds"] - first["audio_seconds"]
    if elapsed <= 0:
        raise ValueError("Insufficient measured audio duration")
    result = {"schema_version": 1, "transport": mode, "windows": len(rows),
              "producer_pushes": last["pushes"], "observed_audio_seconds": last["audio_seconds"],
              "post_first_window_seconds": round(elapsed, 3),
              "post_first_window_underruns": last["underruns"] - first["underruns"],
              "underruns_total": last["underruns"],
              "fill_ms_range": [min(x["fill_ms"] for x in rows), max(x["fill_ms"] for x in rows)],
              "scope": "host transport counters only; not sound quality, device audibility or ROM parity"}
    if mode == "bridge":
        result.update({k: last[k] for k in ("overflow_drops", "trim_events", "trimmed_frames", "stretch_events")})
        result["post_first_window_overflow_drops"] = last["overflow_drops"] - first["overflow_drops"]
    else:
        result["nonzero_fraction"] = sum(x["nonzero"] for x in rows) / sum(x["total"] for x in rows)
        result["peak_s16"] = max(x["peak"] for x in rows)
        result["scope"] += "; direct mode additionally observes PCM amplitude"
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--log", type=Path, required=True)
    parser.add_argument("--report", type=Path, required=True)
    parser.add_argument("--max-underruns", type=int, default=None,
                        help="Optional post-first-window threshold; not a fidelity gate")
    args = parser.parse_args()
    try:
        if args.max_underruns is not None and args.max_underruns < 0:
            raise ValueError("Threshold cannot be negative")
        with args.log.open("rb") as fh:
            source_hash = hashlib.file_digest(fh, "sha256").hexdigest()
            fh.seek(0)
            result = summarize(line.decode("utf-8", errors="replace") for line in fh)
        result["log_sha256"] = source_hash
        result["threshold"] = args.max_underruns
        result["threshold_passed"] = (None if args.max_underruns is None else
                                      result["post_first_window_underruns"] <= args.max_underruns)
        with args.report.open("x", encoding="utf-8") as out:
            json.dump(result, out, indent=2)
            out.write("\n")
        print(json.dumps(result, indent=2))
        return 2 if result["threshold_passed"] is False else 0
    except (OSError, ValueError) as error:
        print(f"Audio evidence refused: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
