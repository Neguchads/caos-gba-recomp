# Branch lifecycle and audit

- **development:** integration for all scoped topic PRs. Require exact-head host matrix, native runtime, repository policy, workflow audit and sanitizers. Record solo-maintainer review limits.
- **master:** existing default/publication branch, historical runtime snapshot. Only documentation-only public-page PRs until independent review, legal clearance and real-ROM gates are satisfied. No wholesale merge of development.
- **Topic refs:** feature/, fix/, hardening/, docs/, research/, chore/, test/; Dependabot uses its own namespace. Start from current development. External contributors may use their own branch names.

## Audit snapshot

2026-12-01: 14 refs initially, 10 already integrated, 2 permanent, 2 active. PR #11 subsequently merged at 94411004610d44963ddc8db50a8a99aa0a9b6d25. Orphan audio work was reconciled in PR #12, retaining its original commit. Governance PR is stacked on #12; integrate #12 first. Master-only homepage history is preserved.

## Safe cleanup

Authenticate GitHub CLI and Git credentials, then use a trusted clone:

```sh
python scripts/audit_branches.py
python scripts/audit_branches.py --apply
git fetch --prune
```

Dry-run is default. Apply checks exact merged PR ancestry, no open PR, and an exact remote ref lease. It never deletes permanent or protected refs or exclusive commits. Review dry-run first. GitHub admin access is not available through the current integration, so remote deletion and administrative settings are not claimed as completed.

## Administrative settings

Settings > Rules > Rulesets: target development, require PR, block force push/deletion, require four Host CI jobs, two runtime jobs and three security jobs. Do not enforce a reviewer count that blocks a solo maintainer on development. Target master separately: require PR, block force push/deletion, require independent release review. Until release gates close, only approved documentation publication PRs are allowed. Enable automatically delete head branches after merge and Issues in Settings > General. Select actual current check names. The source-controlled gate is not server-side protection; no release promotion is authorized.
