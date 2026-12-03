"""Read-only PR routing gate. Not a substitute for server-side protection."""
import json
import os
from pathlib import Path
import re
import subprocess

TOPIC = re.compile(r"(?:feature|fix|hardening|docs|research|chore|test)/[a-z0-9][a-z0-9._/-]*$")
PUBLICATION = re.compile(r"docs/public-[a-z0-9][a-z0-9._-]*$")
REPO = "Neguchads/caos-gba-recomp"
CDOS_BRANCHES = frozenset({
    "feature/cdos-f1-menu",
    "feature/cdos-sdlgpu",
    "feature/cdos-controls",
    "feature/cdos-mods",
    "feature/cdos-audio",
    "feature/cdos-launcher",
})
CDOS_TRACKING_FILES = frozenset({"ROADMAP.md", "HANDOFF.md", "docs/CDOS_PARITY.md"})


def publication_path(path):
    return (path in {"README.md", "README.pt-BR.md", "README.en.md"}
            or path.startswith(("assets/dashboard/", "assets/readme/"))
            and path.endswith(".svg"))


def validate(base, head, same_repo, paths):
    if base == "development":
        if same_repo and not (TOPIC.fullmatch(head) or head.startswith("dependabot/")):
            raise ValueError("Use a scoped topic branch targeting development")
        if same_repo and head.startswith("feature/cdos-"):
            if head not in CDOS_BRANCHES:
                raise ValueError("Use the topic branch assigned to one CDOS slice")
            missing = CDOS_TRACKING_FILES.difference(paths)
            if missing:
                raise ValueError("Update slice tracking files: " + ", ".join(sorted(missing)))
    elif base == "master":
        if not same_repo or not PUBLICATION.fullmatch(head) or not paths or not all(map(publication_path, paths)):
            raise ValueError("Publication branch accepts documentation-only PRs; runtime release is gated")
    else:
        raise ValueError("Unexpected integration target")


def main():
    if os.environ.get("GITHUB_EVENT_NAME") != "pull_request":
        print("Branch routing applies to pull requests only")
        return
    event = json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text(encoding="utf-8"))
    pr = event["pull_request"]
    base, head = pr["base"], pr["head"]
    parents = subprocess.check_output(["git", "rev-list", "--parents", "-n", "1", "HEAD"], text=True).split()
    if len(parents) != 3 or parents[1] != base["sha"] or parents[2] != head["sha"]:
        raise ValueError("Unexpected PR checkout; cannot establish reviewed diff")
    paths = subprocess.check_output(["git", "diff", "--no-renames", "--name-only", "-z", parents[1], "HEAD"]).decode("utf-8").split("\0")
    validate(base["ref"], head["ref"], head["repo"]["full_name"].lower() == REPO.lower(), [p for p in paths if p])
    print("Branch routing passed")


if __name__ == "__main__":
    main()
