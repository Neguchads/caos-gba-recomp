# Branch lifecycle and audit

- **development:** integration for all scoped topic PRs. Require exact-head host matrix, native runtime, repository policy, workflow audit and sanitizers. Record solo-maintainer review limits.
- **master:** existing default/publication branch (no `main` ref), historical runtime snapshot. Only documentation-only public-page PRs until independent review, legal clearance and real-ROM gates are satisfied. No wholesale merge of development.
- **Topic refs:** feature/, fix/, hardening/, docs/, research/, chore/, test/; Dependabot uses its own namespace. Start from current development. External contributors may use their own branch names.

## CDOS parity pull requests

| Slice | Topic branch | Destination |
|---|---|---|
| 1. F1 and local saves | `feature/cdos-f1-menu` | `development` |
| 2. SDL3 GPU graphics | `feature/cdos-sdlgpu` | `development` |
| 3. Controls | `feature/cdos-controls` | `development` |
| 4. Local mods | `feature/cdos-mods` | `development` |
| 5. Audio and intro | `feature/cdos-audio` | `development` |
| 6. Standalone launcher | `feature/cdos-launcher` | `development` |

Keep one PR per slice. PR #17 owns the F1 and local-save slice. Start each subsequent topic from the latest `origin/development` after its required predecessor merges. Use an independent worktree if another topic is open. The PR diff must contain only its own implementation, tests, and evidence. Create the PR when the branch has reviewable work.

Open each PR as a draft. Include acceptance scenarios, observed results, remaining checks, and rollback instructions. Update `ROADMAP.md`, `docs/CDOS_PARITY.md`, and `HANDOFF.md` in the same PR. Record branch, base revision, PR, verification status and resume point in the handoff. Update those documents when the slice changes status. The branch policy checks topic names and the presence of all three files.

Move a PR to ready once its criteria pass. Require green CI against the latest development base. Use squash merge for slice PRs and record the integrated commit in the next handoff update. The master branch remains the public default and follows its publication gate. A runtime release requires its own explicitly approved promotion.

## Audit snapshot

2026-12-01: 14 refs initially, 10 already integrated, 2 permanent, 2 active. PR #11 subsequently merged at 94411004610d44963ddc8db50a8a99aa0a9b6d25. Orphan audio work was reconciled in PR #12, retaining its original commit. PR #12 merged at 15dddb8cef448b0e4f3e85033cf25d62275cfe65 and PR #13 merged at 2c82627883a3b07e06317a593b8f0627dfefa99e after nine successful jobs each. PR #15 refreshed the public page at 4db1075e4ad6ffff75fcc5199e6fc0a7644ea1c3. The consolidation candidate joins both exact parent histories and retains development's generated evidence. See [consolidation audit](CONSOLIDATION_AUDIT.md).

## Safe cleanup

Authenticate GitHub CLI and Git credentials, then use a trusted clone:

```sh
python scripts/audit_branches.py
python scripts/audit_branches.py --apply
git fetch --prune
```

Dry-run is default. Apply checks exact merged PR ancestry, no open PR, and an exact remote ref lease. It never deletes permanent refs (`master`, `main`, `development`), protected refs, non-topic branches or exclusive commits. Review dry-run first.

## GitHub rulesets

- [development ruleset](https://github.com/Neguchads/caos-gba-recomp/rules/28698675) requires a PR, resolved discussions, squash merge and nine GitHub Actions checks against the current base. The checks cover four host jobs, two synthetic runtime jobs, repository policy, workflow audit and sanitizers.
- [master ruleset](https://github.com/Neguchads/caos-gba-recomp/rules/28698676) requires a PR, resolved discussions and the publication-scope check. That check permits only public README files and README/dashboard SVGs from in-repository docs/public-* branches. Runtime promotion still requires an independently reviewed change to the release policy.
- Both rulesets block force pushes and deletion. Approval count is zero for the solo-maintainer workflow. Topic branches are removed only by the post-merge audit.

## Development workflow

See [specification, verification and directory ownership](DEVELOPMENT_WORKFLOW.md).


## Portfolio adoption

See [Chad Branch Governance v1.0](BRANCHES.md). Existing slice routing, naming and public-scope rules remain authoritative; the topic budget is advisory and agents may not run cleanup in apply mode.

## CAOS branch budget

Three total refs preferred, four maximum in normal operation. Follow the ordered closure plan in [BRANCHES.md](BRANCHES.md#closure-plan--2026-12-14). The audit reports exact squash tree equivalence separately; apply mode remains ancestry-only and owner-only. No new topics while over budget.
