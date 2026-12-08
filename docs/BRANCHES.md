# Chad Branch Governance v1.0 — CAOS GBA

The two permanent refs are master (existing upstream-linked public branch) and development (integration). Do not create a competing main or rename master. Existing public-scope gate and nine-check development ruleset remain authoritative; no runtime promotion to master without separately reviewed release-policy approval. Both refs reported protected at this checkpoint.

Target zero to three active human topic refs; seven total active human/permanent refs only as a documented exception. Review inactivity after seven days. Use short lowercase English kebab-case topics compatible with the existing branch-policy gate: feature/f1, fix/saves, docs/branches, hardening/ci. Existing slice PRs #17 and #23 keep their current names, dependency order and exact heads; no renaming active PRs. Preserve mandatory updates to ROADMAP.md, HANDOFF.md and docs/CDOS_PARITY.md for runtime slice PRs, existing squash policy, real-ROM/legal gates and all native acceptance requirements.

Keep bot and approved recovery refs outside the human topic budget. Use existing scripts/audit_branches.py in dry-run mode for an owner-reviewed cleanup inventory; only the owner authorizes and performs deletion after verifying exact tip, ancestry, semantic equivalence, provenance and absence of PR dependencies. Agents must not delete refs. No direct pushes, force pushes, security changes or new authority. Administrative settings remain separate. The advisory machine-readable policy is .github/branch-governance.json.

## Recovery inventory — 2026-12-07

Development baseline 1cf96c3d7257d2e13f6bb7c10edfc69db13827e4. All refs retained.

| Ref | Exact tip | Protection |
| --- | --- | --- |
| `chore/pr-workflow` | `d9cce8be6b9f7aa412e0635f8d956408f53ddd14` | not reported protected |
| `chore/spec-workflow` | `96603d2b876a7cccbba97ed8210f59158faf749c` | not reported protected |
| `development` | `1cf96c3d7257d2e13f6bb7c10edfc69db13827e4` | reported protected |
| `docs/public-development-workflow` | `bc104c166a345358a914d51fbec0415bfa1ed955` | not reported protected |
| `docs/public-governance` | `09cde2a94a2ca83b8bde82e2d58296c31dc1c71b` | not reported protected |
| `docs/public-scope-ci` | `a46d3e1394e94e81c6729c143b25cce042df0f23` | not reported protected |
| `feature/cdos-controls` | `67002ec28e3f4b64c1d031f69fb5d6c74c2ab1f6` | not reported protected |
| `feature/cdos-f1-menu` | `5a26cb6210c4b761c55dec0581edb966f0c6e063` | not reported protected |
| `master` | `affdffe54c7774f0083c3ea9f096df4cb7dd9c59` | reported protected |


## Read-only policy validation

Vendored from CHAD reference commit `06bcd5f3694ee05420798760f80ec03824482c86`. Run `python scripts/branch_governance.py .github/branch-governance.json`; optional `--inventory` accepts a JSON list of unique branch names. Existing CI runs seven contract tests. Reports are advisory, not deletion approval, equivalence proof or settings enforcement. Keep local exceptions and stronger gates.
