"""Authenticated live inventory; dry-run by default, exact lease cleanup only."""
import argparse
import json
import subprocess
from urllib.parse import quote

REPO = "Neguchads/caos-gba-recomp"
PERMANENT = {"master", "main", "development"}
from branch_policy import TOPIC


def api(path, paginate=False):
    cmd = ["gh", "api", f"repos/{REPO}/{path}"]
    if paginate:
        cmd += ["--paginate", "--slurp"]
    result = json.loads(subprocess.check_output(cmd, text=True, encoding="utf-8"))
    return [item for page in result for item in page] if paginate else result


def eligible(branch, history):
    name, sha = branch["name"], branch["commit"]["sha"]
    if (name in PERMANENT or branch["protected"] or
            not (TOPIC.fullmatch(name) or name.startswith("dependabot/")) or
            any(p["state"] == "open" for p in history)):
        return None
    return next((p["base"]["ref"] for p in history if p.get("merged_at")
                 and p["head"]["sha"] == sha and p["base"]["ref"] in PERMANENT), None)


def squash_equivalent(pr, sha, base, read):
    """Exact tree equivalence and target ancestry only; no patch heuristics."""
    merge_sha = pr.get("merge_commit_sha")
    if not merge_sha or pr.get("head", {}).get("sha") != sha or not pr.get("merged_at"):
        return False
    head = read(f"git/commits/{sha}")
    merged = read(f"git/commits/{merge_sha}")
    return (head["tree"]["sha"] == merged["tree"]["sha"]
            and read(f"compare/{merge_sha}...{quote(base, safe='')}")["behind_by"] == 0)


def candidates():
    branches = api("branches?per_page=100", True)
    prs = api("pulls?state=all&per_page=100", True)
    by_head = {}
    for pr in prs:
        if pr.get("head", {}).get("repo") and pr["head"]["repo"]["full_name"].lower() == REPO.lower():
            by_head.setdefault(pr["head"]["ref"], []).append(pr)
    for branch in branches:
        name, sha = branch["name"], branch["commit"]["sha"]
        base = eligible(branch, by_head.get(name, []))
        if not base:
            print(f"KEEP {name}: permanent, protected, open or no exact merged PR")
            continue
        if api(f"compare/{quote(base, safe='')}...{sha}")["ahead_by"] != 0:
            pr = next(p for p in by_head[name] if p.get("merged_at") and
                      p["head"]["sha"] == sha and p["base"]["ref"] == base)
            if squash_equivalent(pr, sha, base, api):
                print(f"SQUASH-EQUIVALENT {name} {sha}: PR #{pr['number']}; owner review, recovery backup and dependency check required; never auto-delete")
            else:
                print(f"KEEP {name}: exclusive or unproven commits")
            continue
        yield name, sha, base


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--apply", action="store_true", help="Delete exact merged topic refs only")
    args = p.parse_args()
    for name, sha, base in candidates():
        print(f"{'DELETE' if args.apply else 'ELIGIBLE'} {name} {sha} -> {base}")
        if args.apply:
            # A lease refuses concurrent ref movement. No permanent ref updates.
            subprocess.run(["git", "push", f"--force-with-lease=refs/heads/{name}:{sha}",
                            f"https://github.com/{REPO}.git", f":refs/heads/{name}"], check=True)


if __name__ == "__main__":
    main()
