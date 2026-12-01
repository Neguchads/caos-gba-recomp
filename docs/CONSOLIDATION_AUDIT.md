# Consolidation audit — 2026-12-01

## Scope and history

No new features, no force push, no history rewrite, no dependency pin changes and no game release. The repository's actual default branch is master; no main ref exists. Integration candidate `chore/consolidation` joins the reviewed development parent `2c82627883a3b07e06317a593b8f0627dfefa99e` and publication parent `4db1075e4ad6ffff75fcc5199e6fc0a7644ea1c3`. Shared ancestor: `f00abd91ee8338b4378e279e1aa4a5a3a8ab8525`. Six publication-only commits (PRs #7, #14 and #15 including merge commits) affect six paths: README, four generated dashboard SVGs and the identical hero SVG. Resolve README by combining current development instructions, publication navigation and verified status; retain development's generated SVGs and shared hero. Preserve all publication history as a second parent. No old runtime or extracted background is reintroduced.

The publication branch stays documentation-only until the release contract is satisfied. History synchronization means master is an ancestor of the integrated development branch; it does not mean identical trees or authorization to publish the candidate runtime.

## Branch inventory

Snapshot before creating the integration candidate: 17 refs, including two permanent refs and 15 integrated topic refs. Compare of each pre-existing topic head against its actual PR target returned zero exclusive commits (PR #15 exact README merge verified separately). Recheck before deleting any ref; cleanup is not executed through the current connector.

| Topic branch | Exact head | Merged PR | Target |
| --- | --- | --- | --- |
| `chore/branch-governance` | `23004f7f176901db973ac88cc11712bc969f1cd3` | [#13](https://github.com/Neguchads/caos-gba-recomp/pull/13) | development |
| `docs/public-homepage` | `7e9430cb35ad160e48fbe94aa239b22c1337731a` | [#7](https://github.com/Neguchads/caos-gba-recomp/pull/7) | master |
| `docs/public-live-dashboard` | `ac51ae203cb3c942c83b85f7c3bc591cf104ee59` | [#14](https://github.com/Neguchads/caos-gba-recomp/pull/14) | master |
| `docs/public-consolidation` | `6ca0a512cc767573b6eaa6932d92af848533e76d` | [#15](https://github.com/Neguchads/caos-gba-recomp/pull/15) | master |
| `feature/audio-evidence-and-quality` | `b4c0f593145255a207f1aafdb3728018ecfdbc4f` | [#12](https://github.com/Neguchads/caos-gba-recomp/pull/12) | development |
| `feature/dev-session-console` | `e8c4b288150473b13fa86f32e13ac91701b94985` | [#11](https://github.com/Neguchads/caos-gba-recomp/pull/11) | development |
| `feature/ecosystem-reuse` | `d40e764987ddb8348d53cc5cf112f977542be2b7` | [#8](https://github.com/Neguchads/caos-gba-recomp/pull/8) | development |
| `feature/f1-project-presentation` | `6c39517898cc5b25f15cb2bc9a9b64ebb072c0c8` | [#6](https://github.com/Neguchads/caos-gba-recomp/pull/6) | development |
| `feature/launcher-governance-devtools` | `5040029ba1fdabf9b54bee134abe6e8cf495a2ee` | [#10](https://github.com/Neguchads/caos-gba-recomp/pull/10) | development |
| `feature/local-playtest-profiles` | `cea0224b3b7d44f5208df4a663c8690a945a35b1` | [#9](https://github.com/Neguchads/caos-gba-recomp/pull/9) | development |
| `hardening/definitive-foundation` | `a55eac2c8ce81dbd1cce7dfb34bf99141d36aa0d` | [#1](https://github.com/Neguchads/caos-gba-recomp/pull/1) | development |
| `hardening/local-runtime` | `51bd78e7805ba51ea0a951d8e88c964aad075435` | [#2](https://github.com/Neguchads/caos-gba-recomp/pull/2) | development |
| `hardening/presentation-safety` | `c110368075efbf2ad810c2cbea6196a83a8b5e07` | [#5](https://github.com/Neguchads/caos-gba-recomp/pull/5) | development |
| `hardening/release-readiness` | `7aa2e18aab5df002854d2745f8196d55153a5086` | [#4](https://github.com/Neguchads/caos-gba-recomp/pull/4) | development |
| `hardening/save-integrity` | `9ec06cc1fd6bcf1e0a7f01e89573a7abe2b4e95e` | [#3](https://github.com/Neguchads/caos-gba-recomp/pull/3) | development |

## Validation and review

- PR #13 exact head 23004f7: [host matrix](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46770924811), [runtime matrix](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46770924885), [security matrix](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46770924937), all nine passed.
- PR #12 exact head b4c0f59: all nine passed including pinned audio mixer/clock tests. PR #15 reviewed README-only; master has no native CI workflow.
- Source review of branch cleanup, local build test list, state adapter, state parsing, repository policy, manifest packaging and audio evidence. Corrections: protect main and non-topic refs from cleanup; include branch policy tests in local build and fail if host CTest discovers zero tests; correct checkpoint log newline escaping; clarify trusted-state preflight limits. No new runtime behavior beyond correcting diagnostic output.
- Submodule pins preserved: cvaos bc23d849d578c35ae12a5cec4e66549c3021a5be; GBARecomp 19ecf46aca5f306620e56f942e8e49a958320a14; recomp-ui 028fa5c238265090a6596d1256168bb0b69b0e60.
- Development tree scan found no tracked GBA ROM, battery save, state, HDBG, executable, DLL or BIN paths. Historical extracted assets remain in master/history. Root license and redistribution rights are unresolved.
- Fresh nine-job CI is required for the exact reconciliation candidate. Record post-merge verification separately. Tests are ROM-free and synthetic; physical input, real audio, campaign, local launcher and state restore remain unverified. The pinned state loader does not provide a hostile-file sandbox; only trusted local snapshots are supported. Independent release review is not available in this session.

## Administrative blockers

The connector returns no rulesets, protection reads are HTTP 403, and it exposes no branch deletion, default-branch change or administrative settings mutation. No remote cleanup, branch protection, main rename or Issues enablement is claimed. Use the existing audited cleanup tool only with authenticated maintainer credentials and after reviewing its dry-run. No automatic deletion, force push or release promotion performed.
