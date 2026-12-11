# CAOS definitive edition handoff — 2026-12-01

Baseline: `f00abd91ee8338b4378e279e1aa4a5a3a8ab8525` (master). Integration: development; topic: hardening/definitive-foundation.
No prior Actions runs or open PRs/issues were returned at intake.

## PR workflow handoff � 2026-12-03

The PR workflow change is isolated on `chore/pr-workflow`, based on development at `2784ac0`. PR #17 remains the F1 and local-save slice. Subsequent slices start from the integrated development base and use the topic names in [branch strategy](docs/BRANCH_STRATEGY.md#cdos-parity-pull-requests). Carry forward status, verification and the next open item in the roadmap and handoff. GitHub rulesets 28698675 and 28698676 are active. Local branch-policy tests cover the six allowed slice names and the three required tracking files.

Implemented in this candidate:
- ROM-free host-only CMake path; Release test assertions retained.
- Correct stale 960x640 test expectations; config parsing rejects malformed/out-of-range/non-finite values transactionally.
- New installations opt out of gameplay-changing QoL and HD text; existing valid settings remain honored.
- Reject wrong-size ROM files before allocating; synthetic hash and invalid-size tests.
- Smoke sweep no longer defaults missing counters to zero or accepts failed parking.
- Remove two background blobs described by baseline commit as extracted from the GBA from the candidate tree; history and master remain unchanged.

Validation: [initial CI run 46734030512](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46734030512) built Linux Debug/Release, but ActionSystemTest failed (current mask copied before edge detection). Linux Release passed the other four tests. The follow-up stages pending input separately and tests hotkey re-press; new CI is required. Hash known vectors now include high-bit bytes. HD background parser validates bounded dimensions and exact payload size; synthetic tests added. No ROM, generated shards, or game save fixtures are available in this session. Do not claim game completion, platform parity, or license clearance.

Next: resolve first CI failures; verify pinned dependency terms and project license scope; add mode-aware deterministic oracles, local-only ROM preparation, save/rewind regression tests, and graphics/audio parity. See docs/DEFINITIVE_RELEASE.md.

Follow-up CI [46734318327](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46734318327): Linux Release passed six host tests; Linux Debug caught a pre-existing out-of-bounds write in the map-reveal test fixture (row 36 in a 35-row vector). The fixture is now deliberately sized to 40 rows so it can verify ignored rows without undefined access. Re-run required. Issue creation returned HTTP 410 because repository issues are disabled; track outstanding work in docs/DEFINITIVE_RELEASE.md until the owner enables issues.

## Integration and next slice
PR #1 merged into development at 0e04e83e722d9d06841f85ec4caa9920432cd797; [CI 46734580034](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46734580034) passed all 24 host executions across Windows/Linux Debug/Release. Solo-maintainer integration; no independent approval or game parity claimed.

Local runtime slice: private build driver with ROM identity gate, required AOT output checks and generated directory isolation; synthetic toolchain/desktop linkage CI; safe widescreen guest-memory reads with host-only graphics tests; explicit ROM/save CLI behavior. This slice requires fresh CI and real local ROM execution. Master unchanged.

Mode-aware runner added after cross-checking pinned cvaos structs: corrected game mode, character, area, room and RNG addresses. Deterministic input batches, actual checkpoint predicates, positive native calls, zero misses, local SRAM copy and replay observations; unit tests mock the transport only. No verified real gameplay route yet. See docs/LOCAL_SCENARIOS.md.

PR #2 merged at 71eb09553e89f70f4fc0eb1f9d32558f837e85e5. Host CI [46756251838](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46756251838) and Linux runtime synthetic linkage [46756251870](https://github.com/Neguchads/caos-gba-recomp/actions/runs/46756251870) succeeded. No real ROM was used. New save-integrity slice refuses permanent grants if a battery backup cannot be made, never overwrites backups, rejects save path aliases, stages configuration writes and adds full Windows MinGW/SDL2 synthetic linkage CI. Atomic rename is not a power-loss durability claim; a stale .write-lock directory may require manual removal after confirming no writer is running. New CI required.

PR #3 merged at 840ea57eefffb06b2baae33ea4569bb081536558. All four host jobs (46756934626) and both Windows/Linux synthetic full runtime jobs (46756934682) passed. PR #4 corrects the static coverage oracle against pinned runtime_arm_default_aborts.cpp (native_calls is overlay calls), adds optional state restoration/rejection comparison, local build/launch and save directory support, and avoids rewriting an existing cleanroom BIOS or BIOS sidecar. Real ROM runs are still required; no independent review claimed.

Presentation safety follow-up: use cvaos packed room-map coordinates and both 40-row bitplane halves; verify right half in host test. Bound guest text reads, disable HD capture when off, cap/lock capture storage, avoid per-frame SDL controller ref leaks, gate normal gameplay writes by verified mode, and fix malformed loadout direction/kill count overflow. These are source-level corrections with fresh host/synthetic CI required; real rendering/gameplay parity is still pending.

PR #5 merged at 19dd4673a1b1531d3a3128c99225d39d226aead5, six CI jobs passed. Presentation slice adopts CDOS reference main 0162a160: feature registry, deterministic dashboards, interactive portal, original SVG hero, README navigation and native Dear ImGui scoped theme/F1 adapter. F1 previously loaded slot 1; Ctrl+F1 now loads it and Shift+F1 saves it when UI is available. No default-branch runtime promotion; real visual/input validation and upstream licensing remain pending.

Presentation follow-up: Windows dashboard mismatch was CRLF checkout; generated text now explicitly LF. Actual pinned recomp-ui renderer pushes its own tokens, so adapt that renderer directly: card backgrounds, visible focus, wrapped descriptions and compact header. MIT verified at renamed recomp-ui pin and nested arm-recomp-core pin; root rights remain unresolved.

Added ROM-free native menu renderer smoke target covering four desktop sizes, actual adapted renderer draw data and theme token checks. Windows and Linux synthetic workflows now require this target and CTest.

PR #6 merged at 91458800c40230547af11068e75810433f4b62e1 after all six jobs passed, including native ImGui renderer smoke on Windows/Linux. Ecosystem reuse slice: private hash-verified AOT cache (CDOS build-cache concept), menu settings search (CCOD concept), serialized state/replay oracle (MinishCap concept). No external code copied. See docs/ECOSYSTEM_RESEARCH.md. Fresh CI and ROM-backed evidence required.

PR #8 merged at fca0dd0b9f10ae8cf04155c7ec2ad9816c5b7e5d after all six CI jobs (46764221431, 46764221397) passed. Local playtest profile slice: isolated named/disposable launch, user-provided SRAM copy, validated data-only HD background pack, state slots adjacent to battery save rather than ROM, and fail-closed battery replacement. Runtime adapter and host tests require fresh CI; real SRAM/asset display tests pending. See docs/LOCAL_PROFILES.md.

Launcher/governance/dev slice: local SDK manifest and packager, six issue forms, pinned workflow audit and sanitizer host CI, experimental native area checkpoint bank enabled in test profiles. See docs/RECOMPLAUNCHER.md and docs/DEV_TOOLS.md. Actual launcher, real gameplay, direct native warp and independent audit pending; issue feature may be disabled on fork.

Added persistent menu themes and location diagnostics. First zizmor audit flagged missing Dependabot cooldown; configured seven days rather than suppressing the finding.

PR #10 merged at 84d1b1e91c66f478a74ca1666a057cca40aa8008 after nine checks passed (host 46768346532, runtime 46768346515, security 46768346537). New session-console slice: compatible checkpoint browser, same-buffer area preflight, bounded local state reads and atomic writes. Synthetic structural fixtures only; real-ROM restore and direct warp still pending.

PR #11 merged at 94411004610d44963ddc8db50a8a99aa0a9b6d25 after nine successful checks. Reconcile orphan audio commit e716d44285c5ae38b337ba7f047717107620ff6c with current development; retain checkpoint/launcher settings and explicit profile-local HD margins. Superseded dashboard snapshot will be regenerated in branch governance PR. Real ROM/device tests remain pending.

Branch audit: 14 initial refs, 10 integrated, 2 permanent, 2 active. PR #11 merged. PR #12 reconciles orphan audio work; this stacked governance candidate adds routing/cleanup tests and refreshed evidence cards. Admin rulesets and remote ref deletion require maintainer access. See docs/BRANCH_STRATEGY.md.

## Consolidation checkpoint

PR #13 merged at 2c82627883a3b07e06317a593b8f0627dfefa99e after all nine jobs succeeded. PR #15 merged at 4db1075e4ad6ffff75fcc5199e6fc0a7644ea1c3 as README-only publication. Reconcile these parents in chore/consolidation without restoring historical runtime/assets or replacing current generated cards. See docs/CONSOLIDATION_AUDIT.md for the exact branch inventory, conflict decisions, CI evidence and administrative limitations. Correct cleanup safeguards, missing local branch tests, zero-test CI acceptance, state diagnostic line breaks and misleading corruption wording; no feature expansion. Fresh candidate CI required. Next work is validation and administrative cleanup only; no new features or release until all existing gates close.

## Workspace synchronization handoff — 2026-12-03

The development workflow now records the specification, verification and folder conventions. Local verification evidence is ignored by Git. Publication workflow setup is recorded in PRs #19 and #22, with the README-only verification in PR #21. The development workflow change is tracked in PR #20. Resume the F1 slice in PR #17 after the governance changes integrate.

### Controls checkpoint - 2026-12-05

Feature branch: feature/cdos-controls from development 1cf96c3. This slice edits the runtime Controls panel. Existing keybinds.ini mappings remain in force until the player customizes a binding, and Restore Defaults resumes inherited launcher/default bindings. Esc or Guide cancels capture. The mouse target uses window coordinates under SDL logical scaling. The left stick remains opt-in to preserve legacy gameplay.

Windows Release built. 14 project CTest checks and 26 Python checks passed. ControlsRuntimeTest exercised keyboard and all mouse button numbers, virtual gamepad state, binding conflicts, rollback, clearing, and a software SDL renderer scaled 3x. NativeMenuTest exercised the actual rendered capture target. A real game window showed the table and saved a secondary keyboard key to the work profile. Desktop automation stopped before the corrected mouse path was repeated interactively. The exact input paths are covered by the SDL test. Still exercise mouse capture and a physical gamepad in the final owner playtest.

Resume with git status on feature/cdos-controls and inspect the independent controls PR, including exact-head CI. Integrate this slice after F1. Graphics work follows controls.

## Active CDOS slice checkpoint — 2026-12-09

- Order remains 1, 3, 2, 5, 4, 6. Slice 1 PR #17 is open/draft and its exact head `1125c049` has 9/9 CI checks green; rendered visual parity and owner device/gameplay checks remain at the end.
- Slice 3 PR #23 is open/draft at remote head `67002ec`. Independent review found SDL Guide was reserved by capture but still bindable/displayed; the fix and regression tests are currently local and uncommitted. Current modified tree passed MinGW Release build, focused CTest 4/4 and host-only MSVC Debug CTest 12/12. Follow-up review, push and exact-head CI remain pending.
- Preserve `.serena/` and the controls worktree. The temporary host-only build directory was created for this checkpoint and is local-only.
- First resume step: inspect `git status --short --branch` and `git diff --check` in the controls worktree, confirm the local patch/docs, get follow-up review, then commit/push PR #23 and verify exact-head CI before starting slice 2.

See `logs/verification/2026-12-09-cdos-controls/verification.md` for commands, results and limits.
- .local-build-host/ remains as generated untracked output; do not stage it.

## Slice 3 completion checkpoint — 2026-12-11

- Controls PR #23 is at `8d1659ffeca44eac3f4b3caa5698f9f4b0b52cc9`; exact-head GitHub CI passed 9/9. Local MinGW Release build and focused CTest 4/4 passed; host-only MSVC Debug CTest 12/12 and policy checks also passed.
- Independent follow-up review found no P0–P2 findings. The Guide input is consistently reserved for host overlay control, rejected by direct and INI binding paths, and labeled as reserved. Tests cover the rejection, label, capture cancellation, Classic GBA preset and PC WASD preset.
- Keep PR #23 draft and collect owner checks at the end: physical-controller navigation/remapping, mouse capture and glyph appearance in the real game window.
- Preserve untracked `.serena/` and `.local-build-host/`; neither belongs in the PR.
- The next authorized slice is 2 (SDL3 SDL_GPU). Its existing worktree is `C:\Users\Desktop\.codex\worktrees\aria-sdlgpu\caos-gba-recomp` on `feature/cdos-sdlgpu`, currently with uncommitted changes based on `origin/development` at `1cf96c3`. Inspect its diff before editing; do not touch other slice worktrees.

Verification details remain in `logs/verification/2026-12-09-cdos-controls/verification.md`.
## Controls CI confirmation — 2026-12-11

- The documentation checkpoint `d938cca` on PR #23 also passed its exact-head GitHub CI: Host 4/4, Runtime toolchain 2/2, Security 3/3 (9/9 total). Controls behavior remains the tested source revision `8d1659f`.
- The controls implementation is developed. PR #23 stays draft for the final physical-controller, mouse-capture and real-window glyph checks after all six slices.
- Next slice remains graphics (2), in the existing `aria-sdlgpu` worktree. Audit that branch's current uncommitted diff before touching it.