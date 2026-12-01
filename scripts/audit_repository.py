"""Fail closed on selected source/repository security policy violations.

This is a bounded policy gate, not a vulnerability scanner or license opinion.
Only tracked paths are considered; no local ROMs or user saves are read.
"""
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PRIVATE = re.compile(r"(?i)(?:\.(?:gba|gbc|sav|srm|state\d*|hdbg|exe|dll|so|pdb|bin)$|(?:^|/)(?:private-aot|recomp_out|generated|\.local-build|\.local-profiles|\.local-launcher)(?:/|$))")
PIN = re.compile(r"^\s*(?:-\s*)?uses:\s*([^\s#]+)", re.M)


def audit(paths, read):
    failures = []
    for path in paths:
        if PRIVATE.search(path):
            failures.append("Private/generated or binary path: " + path)
        if path.startswith(".github/workflows/") and path.endswith((".yml", ".yaml")):
            text = read(path)
            for use in PIN.findall(text):
                if not use.startswith("./") and not re.fullmatch(r"[^@]+@[0-9a-f]{40}", use):
                    failures.append("Unpinned workflow dependency: " + path + ": " + use)
            if re.search(r"\bpull_request_target\b", text):
                failures.append("Privileged PR trigger requires review: " + path)
            if re.search(r"\bwrite-all\b", text):
                failures.append("Broad write permissions: " + path)
            if "actions/checkout@" in text and "persist-credentials: false" not in text:
                failures.append("Checkout credentials retained: " + path)
    return failures


def main():
    raw = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT)
    paths = [p.decode("utf-8") for p in raw.split(b"\0") if p]
    failures = audit(paths, lambda p: (ROOT / p).read_text(encoding="utf-8"))
    for line in failures:
        print(line)
    print(f"Repository policy audit: {len(paths)} tracked paths, {len(failures)} violations")
    return bool(failures)


if __name__ == "__main__":
    raise SystemExit(main())
