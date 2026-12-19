# Chad Branch Governance v1.0 — CAOS GBA

The two permanent refs are master (existing upstream-linked public branch) and development (integration). Do not create a competing main or rename master. Existing public-scope gate and nine-check development ruleset remain authoritative; no runtime promotion to master without separately reviewed release-policy approval. Both refs reported protected at this checkpoint.

Target three total refs in normal operation (two permanent and one active topic); four total is the normal maximum (two active topics). Count every remote ref, including bots and archives, in the total; exceptions to the total need explicit owner approval, a reason and a cleanup date. Existing over-budget refs are grandfathered only for this consolidation; do not create another topic until below the limit. Review inactivity after seven days. Use short lowercase English kebab-case topics compatible with the existing branch-policy gate: feature/f1, fix/saves, docs/branches, hardening/ci. Existing slice PRs #17 and #23 keep their current names, dependency order and exact heads; no renaming active PRs. Preserve mandatory updates to ROADMAP.md, HANDOFF.md and docs/CDOS_PARITY.md for runtime slice PRs, existing squash policy, real-ROM/legal gates and all native acceptance requirements.

Keep bot and approved recovery refs outside the human topic budget but inside the total inventory count. Prefer an owner-controlled local recovery bundle over long-lived archive branches. Use existing scripts/audit_branches.py in dry-run mode for an owner-reviewed cleanup inventory; only the owner authorizes and performs deletion after verifying exact tip, ancestry, semantic equivalence, provenance and absence of PR dependencies. Agents must not delete refs. No direct pushes, force pushes, security changes or new authority. Administrative settings remain separate. The advisory machine-readable policy is .github/branch-governance.json.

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

Vendored from CHAD reference commit `06bcd5f3694ee05420798760f80ec03824482c86`. Run `python scripts/branch_governance.py .github/branch-governance.json`; optional `--inventory` accepts a JSON list of unique branch names. Existing CI runs eight contract tests, including the CAOS-specific two-topic/four-total budget and squash-equivalence proof. The local validator adapts the CHAD reference target without granting new authority. Reports are advisory, not deletion approval, equivalence proof or settings enforcement. Keep local exceptions and stronger gates.

## Historical cleanup plan — snapshot from 2026-12-14

Reuse PR #24; no new governance branch. Current inventory: 11 refs, four open draft PRs (#17, #23, #24, #25), two protected permanent refs. The five previously merged topic heads below are byte-for-byte tree-equivalent to their squash merge commits, which are ancestors of their actual PR target. They have no open PR of their own. This is content preservation, not original-commit ancestry; owner must preserve a recovery bundle and confirm no open PR or local work depends on the ref before deletion. The existing cleanup script now reports this case separately and does not apply deletion to squash-only candidates.

| Branch | PR | Exact topic head | Integrated commit | Shared tree |
| --- | --- | --- | --- | --- |
| chore/pr-workflow | #18 | d9cce8be6b9f7aa412e0635f8d956408f53ddd14 | 6a339affbf704b562b9190d7b45a85147c71b89a | 54c392d8aa7bf7435787a427bbf488e76f2b5b96 |
| chore/spec-workflow | #20 | 96603d2b876a7cccbba97ed8210f59158faf749c | 1cf96c3d7257d2e13f6bb7c10edfc69db13827e4 | bce545c0f1391552e7245ca5e646e67d247a82d0 |
| docs/public-governance | #19 | 09cde2a94a2ca83b8bde82e2d58296c31dc1c71b | a95cdc96efaaaec2b33da0897f029e262720bf9d | a4e0d0262b5320d4553a6c0d6faf4f3ba44529a5 |
| docs/public-scope-ci | #22 | a46d3e1394e94e81c6729c143b25cce042df0f23 | b2ed538e62fb45210be588b66f5124c72acb85b5 | 35ca237ced393627986dca31121846b1014427f0 |
| docs/public-development-workflow | #21 | bc104c166a345358a914d51fbec0415bfa1ed955 | affdffe54c7774f0083c3ea9f096df4cb7dd9c59 | 392273d5044b4d08b5f6b9d7069fd4fcd2dbf6be |

Owner cleanup brings 11 refs to 6 without discarding active code. Merge #24 only after its fresh exact-head CI and review; clean its topic after proof, leaving 5. Then finish owner runtime acceptance and integrate #17 (F1/local saves), #25 (GPU), #23 (controls) sequentially, synchronizing each existing topic to the updated development base, resolving overlapping UI/config/build/docs changes, and rerunning all nine checks. After #17's approved merge and cleanup, four refs remain; then three, then two idle permanent refs. Do not close or delete a draft merely to hit the count. Keep the existing independent-review/release gates and exact owner checks; no further slices or new feature branches until budget and acceptance are satisfied. No changes to server rulesets, permissions, master, or game code.

For owner recovery, fetch all refs in a trusted clone, create and verify an offline bundle with the five exact topic refs before deleting, then use the GitHub branch UI or exact-ref lease cleanup after rechecking tip and PR dependencies. The squash result is not sufficient to authorize deletion of original history. No automated deletion is performed by this PR.

## Integration update

PR #24 merged into development at `4251ad2` after local host checks, independent review and green CI. The original tip `05c8a8b` was archived in a local recovery bundle before its merged ref was removed. The integrated policy requires owner-only cleanup for future refs.

## Live synchronization audit — 2026-12-19

The old 11-ref / four-open-PR inventory above is historical. Current GitHub has five heads: permanent `master` at `1a64100`, permanent `development` at `4251ad2`, and three open topic heads. The local `master` and `development` refs match their upstreams.

| PR | Topic head | Local/remote | Status against base |
| --- | --- | --- | --- |
| [#17](https://github.com/Neguchads/caos-gba-recomp/pull/17) | `feature/cdos-f1-menu` | synchronized | Draft. At audit start `ba9bbc1` was CLEAN with 9/9 green; documentation commit `13d67ca` was then pushed and its refreshed checks must complete before integration |
| [#23](https://github.com/Neguchads/caos-gba-recomp/pull/23) | `feature/cdos-controls` at `239ce3c` | synchronized | Draft, DIRTY against current `development`; defer base sync until the required slice gate |
| [#25](https://github.com/Neguchads/caos-gba-recomp/pull/25) | `feature/cdos-sdlgpu` at `fcaf45a` | synchronized | Draft, DIRTY against current `development`; defer base sync until the required slice gate |

PR #24 is merged and is not an open PR. The audio, mods, and launcher topic worktrees contain local uncommitted changes with no corresponding remote topic refs. Their local branches previously tracked `origin/development` despite being topic work; that tracking metadata is misleading and should be cleared until a safe publication slot exists. Preserve each worktree and its WIP.

The five remote refs exceed the normal four-ref maximum. Policy forbids new topic refs until the count is below the limit, and only the owner may delete refs after recovery and dependency checks. Do not push local-only slices, rebase #23/#25, or delete refs in this audit. The public README is already aligned with the house style; PR #26 merged it into `master` at `1a64100`, and its Roadmap link correctly targets `development/ROADMAP.md`. The local `master` matches `origin/master`, so no homepage follow-up branch is needed.

No game window was opened during this synchronization stage. No release, tag, asset, or RecompLauncher entry was created or published.
