# CAOS definitive edition handoff — 2026-12-01

Baseline: `f00abd91ee8338b4378e279e1aa4a5a3a8ab8525` (master). Integration: development; topic: hardening/definitive-foundation.
No prior Actions runs or open PRs/issues were returned at intake.

## PR workflow handoff — 2026-12-03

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

## Dawn of Sorrow parity handoff

Baseline development 2784ac03482f86267d7a8581de0ec94260a876bc. Reference checkout main 2c3e61d. The [approved roadmap](docs/CDOS_PARITY.md) records six slice-specific gates and the D3D12/Vulkan choice. Feature branches target development. Start from the existing F1 adapter in cmake/AriaRuntimeMenu.cmake and reuse the ten runtime state slots and transaction guard in src/core/save_transaction.hpp. Verify runtime SRAM reload and deferred flush behavior before wiring import from a live session.

The first implementation commit adds a persisted EN/PT-BR setting and live translation of menu navigation and the language card. Windows MinGW/Ninja Release with reused AOT passed 42 CTest cases after building the upstream test targets explicitly. The host-only build passed 12 tests and Python discovery passed 25. Workspace audit passed. The eight-tab layout, complete catalog translation, vector glyphs, SRAM interop, capture, focus handling, RAM editor, quick cheat profiles and interactive verification remain open. Slice 2 follows the full Slice 1 acceptance gate.

The F1 catalog now has eight ordered tabs. Existing cards retain their runtime callbacks. The menu footer draws keyboard, Xbox, PlayStation and Nintendo navigation glyphs based on recent input activity. The native smoke test renders all tabs across four resolutions and exercises all four glyph styles. Controls and Mods & Campaigns are reserved for their feature slices. Interactive validation, complete menu localization, gameplay binding glyphs, binding capture, save import/export, F12, focus settings, RAM editor and quick profiles remain pending. Game translation is deferred until a compatible local mod is identified.

F12 now captures the composed SDL2 frame before presentation and writes a BMP to the SDL user preferences directory for AriaRecomp/Screenshots. A synthetic software-renderer fixture verified the BMP dimensions and pixel color. The native menu test now verifies that the existing state-slot selector reaches slot 10 and clamps there. Added PT-BR labels for the save/load cards. Full Windows CTest passed 42/42. Interactive F12 and real savestate validation are still open. Battery .sav import/export still needs synchronized access to the active SRAM and a verified SHA-256 backup before replacement.

F1 Home now imports and exports 32 KiB SRAM using a local path field. Import preserves live SRAM and any previous disk save with SHA-256 manifests before replacement, then exits so the next launch loads the new battery file. Export requires a new path and publishes with a same-filesystem hard link. F1 also has persisted focus pause/mute options and a Cheats tab EWRAM byte editor gated by the cheat switch and gameplay mode. Normal and Training quick profiles are available. The synthetic SRAM test exercises size rejection, backup failure, locking, hash correctness and export collision handling. The Windows build passed 43 CTest cases. Visible-window verification, complete menu localization and gameplay binding glyphs remain open.

Visible Windows playtest with a private temporary profile confirmed F1 navigation, live PT-BR tab labels, persisted language setting, F12 BMP creation, 32 KiB export, and import of the exported fixture. Import exited cleanly, and the active test save matched the export by SHA-256. The live playtest exposed text fields overlapping descriptions, so editable fields now occupy their own line. The native menu smoke test renders an open text field at all four sizes. CTest passed 43/43 after the layout adjustment. Physical controller, focus transition, in-game RAM editor and savestate restore verification remain open.

PR tracking update on 2026-12-03. [PR #17](https://github.com/Neguchads/caos-gba-recomp/pull/17) is the draft for slice 1 only. The [delivery status](docs/CDOS_PARITY.md#delivery-status) lists the five subsequent topic branches. [PR #18](https://github.com/Neguchads/caos-gba-recomp/pull/18) carries the separate governance work. Resume slice 1 at the outstanding localization, gameplay glyph and interactive checks.

Governance PR #18 merged into development at 6a339aff after all nine checks passed. PR #17 was updated from that base and stays a draft for slice 1. The next update should record fresh acceptance evidence for this slice before any graphics work starts.

Repository organization PR #20 merged into development at 1cf96c3 after all nine checks passed. The F1 topic now includes that base. Publication scope was verified on PR #21 and is required for master. The active slice and its acceptance criteria remain in the parity roadmap.

### Local F1 checkpoint - 2026-12-05

Branch `feature/cdos-f1-menu` at `de264de`, based on development `1cf96c3`. The local diff updates the menu adapter, PT-BR dictionary, glyph drawing, and the native menu smoke test. Controls previews the ten GBA inputs using the host's effective keyboard scancodes and the detected gamepad family, with Xbox labels as fallback. Remapping remains in slice 3. A window check exposed stepper buttons covering the slot description. The candidate aligns the buttons with the card title.

Windows MinGW Release with the existing AOT corpus built successfully. All 43 CTest cases and 26 Windows Python 3.12 tests passed. The workspace audit passed. A real window with an isolated profile displayed the PT-BR Home and Controls tabs before the stepper layout fix. Desktop automation stopped before the revised visual run and physical input checks. The scenario runner still fails at step 0 with `frame progress mismatch` on a 60-frame batch. CMake reports the BIOS dispatch stub. The runner and BIOS build changes remain in slice 6.

Resume with `git status --short --branch` and `git diff`. From the project root in the GBA toolchain environment, run `python scripts/launch_profile.py --exe .local-build/aria_recomp.exe --rom <local-USA-ROM> --disposable`. Check physical-controller navigation, the slot card layout and restore, focus pause/mute, and the bounded RAM editor in gameplay. Integrate F1 before opening the dependent SDL3 topic from development.

### F1 review and verification - 2026-12-05

Independent review identified offscreen keyboard/controller selection and text editing swallowing window and hotplug events. The F1 adapter now scrolls on model navigation, leaves selection alone on pointer hover, forwards non-input events during text editing, and can cancel that edit with the controller back button.

The revised MinGW Release build presented 30 frames in a native window. The full CTest suite passed 43/43, Python discovery passed 26/26, and the GBA workspace audit passed after moving known disposable QA saves under backups with SHA-256. The native renderer test exercises offscreen navigation with a stationary pointer. On the preceding UI build, the slot card displayed its description without overlap and a slot saved on the title screen restored from intro mode 7 to title mode 1. Owner checks at the end: physical controller, focus pause/mute, and a bounded EWRAM write during gameplay.

Delivery order is 1, 3, 2, 5, 4, 6. Use PR #17 for F1. Continue on feature/cdos-controls after the F1 PR is updated with review and current evidence.

## CDOS visual port into GBA F1 - 2026-12-07

Branch `feature/cdos-f1-menu`, commit `e5be2fc`, PR #17 remains open as draft. The default F1 theme now uses the CDOS navy, cyan and crimson palette, matching ImGui control colors and radii, a wider responsive window, and a left sidebar at wide sizes. Narrow windows retain the compact tab grid. The other theme variants retain their earlier tokens. Static review found no remaining issues.

Local Release build passed with `. 'G:\Recomps e Mods\Nintendo\GBA\compiladores\env-gba.ps1' -Quiet; cmake --build .local-build --target aria_recomp --parallel 6`. No automated tests or in-window visual preview were run for this visual change. Owner visual inspection remains for the final playtest. Latest PR checks observed after push were still pending on Windows.

Resume with `git status --short --branch`. The local preview executable is `.local-build/aria_recomp.exe`. Keep PR #17 open until the owner completes the combined F1 checks. Continue in the agreed order only after slice 1 reaches that gate.
## F1 visual port CI follow-up - 2026-12-07

The first Windows synthetic-link job compiled the executable and found that `NativeMenuTest` still expected the former red-biased accent. Commit `6bb8d9c` updates the existing assertion to the CDOS cyan focus accent and crimson primary accent. All nine required PR #17 checks passed on that head. The PR stays in draft pending owner visual inspection and the remaining final F1 playtest. No local automated tests were run for the appearance update.

## SDL2 runtime packaging fix - 2026-12-07

The MinGW runtime staging helper supplied by pinned gbarecomp was defined but not called for aria_recomp, leaving the local executable without SDL2.dll. CMake now calls gbarecomp_stage_mingw_runtime(aria_recomp). The Windows MinGW build passed and staged SDL2.dll, libgcc_s_seh-1.dll, libstdc++-6.dll and libwinpthread-1.dll beside the executable. The profile launcher copies these colocated DLLs into isolated runs. Window startup was not confirmed: the shell policy rejected the child-process launch harness. Owner visual inspection and final slice 1 checks remain pending.


## F1 CDOS visual-parity checkpoint — 2026-12-09

- Goal: finish slice 1 to the CDOS F1 visual and functional contract before starting slice 3. Owner visual/physical checks stay deferred until all six slices are implemented.
- Repository: `G:\Recomps e Mods\Nintendo\GBA\jogos\caos-gba-recomp`; branch `feature/cdos-f1-menu`; HEAD `5a26cb6`; PR #17 remains open/draft. No commit or push for the current local refinement yet.
- Preserved local state: all current F1 edits and `.serena/` are local. Inspect `git status --short --branch` before editing; do not clean or replace the existing AOT build, personal saves or ignored files.
- Readable design source: the CDOS Home capture is `G:\Recomps e Mods\Nintendo\Nintendo DS\castlevania-dos-recomp\assets\screenshots\imgui-menu-f1.png`. The project acceptance is in `docs/superpowers/specs/2026-12-09-cdos-f1-menu-port.md`, `docs/CDOS_PARITY.md`, `docs/UI_DESIGN_SYSTEM.md` and `.agents/skills/cdos-f1-parity/SKILL.md`.
- Current working diff reshapes the Home hierarchy to match CDOS, keeps the ten Aria slots with 1–5 visible and 6–10 expandable, adds pause/mute toggles to Home, adjusts the compact header, expands PT-BR catalog coverage and adds focus pause to the runtime's existing responsive pause loop through the CMake source adapter. These changes have **not** been rebuilt or tested yet.
- Confirmed earlier in this turn, before the latest UI edits: Windows MinGW target reported no work; `NativeMenuTest`, `SaveInteropTest` and `MenuSearchTest` passed 3/3 on the prior local source state. These results do not verify the current diff.
- Current findings: SDL2 and MinGW runtime DLLs are staged beside the previous packaged exe; do not launch a bare exe outside its package folder. The source read confirmed `windowHasFocus` is refreshed from the host pump and the runtime has a pause loop that continues pumping/presenting while paused. A read-only reviewer identified that `PauseForFocus()` was not previously called; the current adapter change connects it but runtime behavior remains unverified.
- Pending for this slice: compile current adapter; run NativeMenu, SaveInterop, MenuSearch and full CTest; verify full PT-BR catalog and generated runtime source; inspect a real window against the reference; check correct slot selection before save/load; audit `.sav` success/error status. Physical controls, focus transitions, and in-game EWRAM/savestate checks are owner-run at the end.
- Next authorized slice: slice 3 (`feature/cdos-controls`) only after slice 1 implementation and automated checks are mature. Keep PR #17 open until the end-of-roadmap owner checks and required review/CI are complete.

First command to resume:

```powershell
git status --short --branch
. 'G:\Recomps e Mods\Nintendo\GBA\compiladores\env-gba.ps1' -Quiet
cmake --build .local-build --parallel 6
```

## F1 CDOS implementation verification — 2026-12-09 (updated)

- Goal/order: implement six CDOS parity slices in order 1, 3, 2, 5, 4, 6; defer the owner's combined physical/gameplay validation until all six are developed. Keep one PR per slice.
- Repo/branch: `G:\Recomps e Mods\Nintendo\GBA\jogos\caos-gba-recomp`, `feature/cdos-f1-menu`, local HEAD before this checkpoint `5a26cb6`; PR #17 is open/draft against `development`, not merged. Current edits are not committed/pushed yet. Preserve `.serena/` and all other unrelated local state.
- F1 changes now include: single scroll-panel Home with cyan section headings/separators; slot-specific Load availability; live focus pause/mute, with `PauseForFocus()` consumed by the runtime's responsive pause loop; expanded PT-BR choice/status translations; updated F1 interaction tests.
- Verification: Windows MinGW Release `cmake --build .local-build --parallel 6` passed; focused NativeMenu/SaveInterop/SettingsRows/MenuSearch/CheatsQol CTest passed 5/5; full CTest passed 44/44; `python tests/test_branch_policy.py` passed 4/4; generated `.local-build/aria_runtime.cpp` contains `host_paused || aria::ui::PauseForFocus()`; `git diff --check` passed. Independent read-only review found no remaining implementation blocker in the slot Load and single-panel UI changes.
- Window evidence: the built runtime process and game window were listed after launch with a unique disposable save path. The Computer Use helper failed twice to activate the returned window (`failed to activate captured window`); no screenshot or visual runtime comparison was obtained. The process was stopped after verifying its executable path, and the unique test save was removed. Keep appearance marked unverified until owner visual check.
- Owner checks at end: compare F1 appearance; physical controller glyph/navigation; locale persistence after restart; focus pause/mute and recovery; F12 file; state save/load; `.sav` valid/invalid import/export and backups; bounded in-game EWRAM write; Normal/Training cheat profiles.
- Local verification record: `logs/verification/2026-12-09-cdos-f1-menu/verification.md` (ignored/local). Continue updating PR #17 with current evidence after commit/push. Do not merge until final owner checks, CI, and project gates pass.
- Next authorized implementation slice after F1 is mature: slice 3 (`feature/cdos-controls`). Create its own branch/worktree and PR per `docs/BRANCH_STRATEGY.md`; do not combine slice files into PR #17.

Resume first with:

```powershell
git status --short --branch
git fetch --prune origin
git branch -vv
```
## Slice inventory discovered — 2026-12-09

The repo already has dedicated worktrees for the later slices. Preserve them and use only when their position in the agreed order is reached:

- Slice 3: `C:\Users\Desktop\.codex\worktrees\aria-controls\caos-gba-recomp`, branch `feature/cdos-controls` at `67002ec`; PR #23 is open/draft. Tracked worktree is clean; keep its untracked `.serena/` data.
- Slice 2: `C:\Users\Desktop\.codex\worktrees\aria-sdlgpu\caos-gba-recomp`, branch at `origin/development`, with uncommitted CMake/config/graphics/shader/test changes and `.serena/`.
- Slice 5: `C:\Users\Desktop\.codex\worktrees\aria-audio\caos-gba-recomp`, branch at `origin/development`, with uncommitted CMake/main/settings changes.
- Slice 4: `C:\Users\Desktop\.codex\worktrees\aria-mods\caos-gba-recomp`, branch at `origin/development`, with uncommitted patch/manifest/test changes.
- Slice 6: `C:\Users\Desktop\.codex\worktrees\aria-launcher\caos-gba-recomp`, branch `feature/cdos-launcher`, one local commit ahead of `origin/development`.
- A detached integration candidate also exists at `C:\Users\Desktop\.codex\worktrees\aria-controls-integration\caos-gba-recomp` (`b55b1d9`); do not treat it as an integrated branch or delete it.

The current open feature PRs are #17 and #23; #24 is governance-only. No PRs currently exist for slices 2, 4, 5 or 6. The delivery table in `docs/CDOS_PARITY.md` records the observed worktree state. Recheck each branch and PR immediately before resuming it.
## F1 CI and PR checkpoint — 2026-12-09

- Current commit: `2ab0e4d` (`feat(f1): match CDOS Home and complete save controls`); pushed branch `feature/cdos-f1-menu` matches `origin/feature/cdos-f1-menu`.
- PR #17 description now records current local evidence, review findings, and the visual-helper limitation. PR remains open/draft and unmerged.
- CI at exact head `2ab0e4d`: Host CI 4/4 jobs pass; Runtime toolchain CI 2/2 pass; Security audit 3/3 pass. Local MinGW build, focused tests 5/5, full CTest 44/44, branch policy 4/4, launcher security 3/3 and repository audit (147 paths, 0 violations) pass.
- F1 is developed and automated gates pass. Owner visual comparison, physical controls, focus transition/audio, actual save/screenshot/RAM/cheat gameplay checks remain for the end of all slices. Computer Use failed twice to activate the runtime window; do not claim a screenshot was reviewed.
- Next in sequence is slice 3. PR #23 and its worktree already exist; audit them before changing anything. Preserve the later-slice worktrees inventoried above and do not begin slices 2, 5, 4 or 6 before completing slice 3.
- Verification record: `logs/verification/2026-12-09-cdos-f1-menu/verification.md` (local/ignored).
## Playable build checkpoint 2026-12-18

Built revision 1125c049 with the private USA ROM. Selected CTest 13/13 and Python 26/26 passed. The private RecompLauncher folder .local-build/launcher-7955ccfd05ac413dbfdc40f8cf6c7bc9 starts in a real window and presents 600 frames. Total process time was 29.77 seconds including startup, so steady 60 FPS remains unproven. BIOS vector dispatch misses at 0x18 and 0x44 were observed. Next investigate boot/IRQ progress and measure frame times during actual gameplay. RecompLauncher application and physical controls remain unverified. See local logs/verification/2026-12-18-playable-launcher/verification.md.
## Progression probe 2026-12-18

A local screenshot at frame 1800 showed the title screen. A loopback input probe using active-low Start and A progressed from title (mode 1) through main menu (mode 2) and intro (mode 7) to InGame (mode 4), as defined by cvaos/include/constants/main.h. The run reached frame 5709 and remained in mode 4. Area and room bytes stayed zero throughout, so movement and a playable room were not demonstrated. The probe script is .local-build/play-probe.py. It uses a disposable save and simulated inputs.
## Gameplay dispatch correction 2026-12-18

Branch fix/gameplay-dispatch is based on 1125c049. The game.toml change adds nine Thumb function entries verified against cvaos assembly. A 10,000 frame input replay reduced interpreted instructions from 50,750,108 to 80,032 and distinct misses from 10 to 2. The remaining addresses 0x18 and 0x44 are BIOS IRQ vectors. Release build, 13 selected CTest checks and 26 Python checks passed. The corrected private launcher folder is .local-build/launcher-dispatch-83f19a74e564417c9917db643944f5fc. The instrumented window run presented 10,000 frames. Its median gap was 16.745 ms, with severe stalls, many at the cadence logger's 360 frame interval. A phase only run is in progress to assess observer overhead. Stable 60 FPS and actual RecompLauncher application operation remain unverified.
## Pausa — candidata jogável e RecompLauncher — 2026-12-18

Objetivo ativo: trecho jogável próximo de 60 FPS e pacote utilizável no RecompLauncher.
Branch fix/gameplay-dispatch, base 1125c049. Alterações locais em game.toml e scripts/make_gameplay_probe.py. Preservar .serena/ e dados pessoais.

O replay local chegou a uma sala com HUD e personagens em 16.500 frames. Movimento por controle físico ainda não foi validado. A janela apresentou 16.500 frames com entrada simulada. Nos últimos 1.500 frames, a soma das fases teve mediana 16,688 ms, média 16,770 ms (estimativa 59,63 FPS), p95 17,140 ms e p99 17,736 ms. Medição instrumentada em Windows/SDL2 D3D11, 1080p/60 Hz. Não mede diretamente intervalos de apresentação. Ainda houve três endereços de dispatch distintos, incluindo vetores BIOS e 0x080221CC.

Build Release passou 13/13 CTest selecionados e 26 testes Python. A pasta privada .local-build/release-0.1.0-rc.1 foi criada com executável, DLLs e manifesto. SHA256 do executável 80F17DE1A231C570776FB3367484833DC47EEE188793754C6B42975BB770719B. A abertura de uma cópia exibiu diálogo Error e não produziu logs. A causa ainda não foi identificada. A pasta anterior launcher-dispatch-83f19a74e564417c9917db643944f5fc abriu no teste longo. As DLLs das duas pastas têm hashes iguais. O aplicativo RecompLauncher ainda não foi validado.

Retomada: verificar o texto do diálogo Error e as dependências de execução fora do PATH de compilação. Depois validar a candidata limpa e a abertura pelo RecompLauncher, testar controles físicos e registrar limites de publicação. Nenhum release externo foi publicado. Código gerado e ROM permanecem locais por restrições de licença.

Primeiro comando na raiz do repositório:
git status --short --branch
## Candidata rc.3 — 2026-12-18

Branch fix/gameplay-dispatch, base 1125c049. Alterações locais em game.toml, scripts de replay e empacotamento, testes e documentação. A entrada Thumb 0x080221CC foi confirmada no cvaos e adicionada. Build Release passou 13/13 CTest e 26 testes Python antes da correção de empacotamento. O teste adicional de empacotamento passou.

A candidata privada .local-build/release-0.1.0-rc.3 contém SDL3.dll e libiconv-2.dll, carregadas dinamicamente pelo SDL2 de compatibilidade do MSYS2. A ausência delas causava falha de inicialização fora do PATH MinGW. O manifesto passou no esquema oficial do SDK fixado. O executável SHA256 é 8053321F9976CB65DA305540859130F6E6DC9D07274507CE93FBB2BDF2E4E45D.

Teste direto em janela, PATH limitado a System32, replay de entrada local, 16.500 frames apresentados e saída 0. Nos últimos 1.500 frames, soma das fases média 16,762 ms (59,66 FPS estimados), mediana 16,735 ms, p95 17,146 ms, p99 17,793 ms. Zero amostras acima de 33,4 ms nessa janela. Uma máquina Windows 1080p/60 Hz. São tempos de fases, não intervalos independentes de apresentação. Restam dois vetores BIOS de dispatch interpretados, 0x18 e 0x44.

O aplicativo RecompLauncher ainda não foi validado em Add a build/Play. O pacote local não deve ser publicado, pois contém código gerado da ROM. Publicação exige revisão de licenças e autorização. Controles físicos permanecem pendentes.

Retomada: abrir a pasta da candidata em Add a build no RecompLauncher, selecionar a ROM própria e validar Play, controles e save isolado. Primeiro comando na raiz:
git status --short --branch
## Verificação visual e de pacote — rc.3

Duas execuções headless com o pacote rc.3, PATH apenas System32 e o mesmo replay terminaram com saída 0. Capturas nos frames 16000 e 16500 mostram deslocamento do personagem e da câmera na sala. O gerador reproduziu o SHA256 do replay de referência 706E812A01013109ACFF939618460109B0D4013CF476A6EEDBFC79248508D52B. A suíte Python passou 27/27 após a correção do pacote. O esquema oficial do SDK fixado aceitou o manifesto. A interface do RecompLauncher ainda não foi testada. O instalador oficial foi baixado e teve SHA256 verificado, com o executável extraído localmente sem instalação.
## Verificação adicional do contrato do launcher

Foi executado um teste local com as funções de validação de entradas e expansão de argumentos extraídas do código da versão 0.95.0-beta.2 do RecompLauncher. O teste usou estruturas mínimas de suporte, aceitou o manifesto e rejeitou um identificador de entrada inválido. A expansão preservou o caminho da ROM com espaços. Uma cópia da candidata rc.3 iniciou com os argumentos do manifesto e criou recompdata/saves/player.sav com 32.768 bytes, saída 0 e PATH limitado ao System32. A interface gráfica do launcher permanece sem validação. A autorização para abrir o aplicativo baixado foi solicitada.
O smoke test reproduzível foi adicionado em scripts/verify_launcher_candidate.py. Ele usa uma cópia temporária apenas dos arquivos de execução, limita PATH ao System32 e verifica o save de 32 KiB. O teste passou na rc.3. A suíte Python passou 28/28.
## Cadência medida na rc.3

A janela apresentou 16.500 frames com replay local e instrumentação SDL_PRESENT_CADENCE. O CSV reteve os últimos 16.384 presents. Os intervalos entre entradas de SDL_RenderPresent deram 59,538 FPS na janela do anel, média 16,796 ms, p50 16,744 ms, p95 17,377 ms e p99 18,577 ms. Houve 10 intervalos acima de 33,4 ms, máximo 102,845 ms. Nos últimos 1.500 presents a taxa foi 59,649 FPS, média 16,765 ms, p95 17,118 ms, p99 17,447 ms, máximo 31,323 ms e zero acima de 33,4 ms. O DWM reportou avanço de uma atualização em 1.496 dos 1.500 intervalos. Medição instrumentada em Windows 1080p/60 Hz, com entrada simulada. A instrumentação consulta DWM por frame e pode afetar a cadência. Não mede scanout físico.

CSV local em .local-build/cadence-rc3-8ec3dca9a5aa48f4a181358c1855aaba/cadence.csv, SHA256 3662848802C7222D40A573641196F0FE3F9B30FC3A589D02568F6FCAFCD2128C. O analisador do GBARecomp confirmou a taxa do anel. A validação de Add a build e Play no aplicativo continua aguardando autorização para executar o software baixado.
## Preparação de release e sincronização — 2026-12-19

### Estado confirmado

- Branch ativa: `feature/cdos-f1-menu`, local e `origin` sincronizadas; o commit de implementação F1 e registro do launcher local é `9bbb18f`, seguido por commits de checkpoint.
- PR #17 continua aberto/draft, base `development`; sua descrição registra o pacote rc.3 e o Add a build local. O Play no launcher e as verificações do proprietário seguem pendentes.
- PR #26 foi integrado por squash em `master` no commit `1a6410031e3398c5f57a2c35c08d9e86aa48622c`; altera somente `README.md`, sem download ou promoção do runtime.
- O RecompLauncher 0.95.0-beta.2 está aberto. A candidata rc.3 consta apenas na biblioteca local. A tela informa quatro itens para conferir e nenhum save. O SHA-1 da ROM USA confere. A sessão Play não foi iniciada.
- Nenhum pacote, ROM ou código gerado foi enviado ao RecompLauncher. A homepage pública foi atualizada apenas com documentação pelo PR #26; não há release pública do jogo. O gate legal segue bloqueado e o de distribuição pendente em `docs/DEFINITIVE_RELEASE.md`.
- `fix/gameplay-dispatch` foi integrada por fast-forward ao head F1 e removida local/remotamente; `b112ad6` continua alcançável por `feature/cdos-f1-menu`.

### Worktrees preservados

- Controles: `feature/cdos-controls` em `239ce3c`, PR #23 draft.
- SDL3 GPU: `feature/cdos-sdlgpu` em `fcaf45a`, PR #25 draft.
- Áudio, mods e launcher mantêm alterações locais ainda não commitadas; sem novos PRs enquanto as fatias anteriores permanecem abertas.
- O worktree de integração de controls segue detached em `b55b1d9`. Preserve `.serena/` e builds locais.
- Esses diffs foram inspecionados e permanecem intactos. Seguir a ordem documentada antes de avançar as próximas fatias.

### Próximo passo

Acompanhar os checks restantes de #17 e manter o estado do launcher atualizado. Não publicar o jogo no catálogo RecompLauncher nem criar release/tag pública enquanto o gate legal estiver bloqueado. Primeiros comandos:

```powershell
git status --short --branch
git fetch --prune origin
git branch -vv
```

## SRAM and repository review checkpoint

- Review of AriaOfSorrow-recomp v0.9.3 exposed reversed SRAM IWRAM mappings. Local cvaos and ROM disassembly confirmed the issue. `game.toml` and Thumb seeds now match the routines.
- Windows MinGW Release build and 13 selected CTest cases passed. The new mapping test passed. `scripts/verify_sram_mapping.py` checked both copied routines and pointers after a 600-frame boot with the local USA ROM.
- Private candidate `.local-build/release-0.1.0-rc.4` passed standalone startup and the disposable 32 KiB save check. Saving at a statue, restarting and loading remain unverified. The previous launcher library entry still points to rc.3.
- Five merged topic refs were archived in `.local-build/branch-archive/merged-20261219-022613.bundle` and removed after matching their squash patches and verifying target ancestry. The bundle preserves the original commits.
- PR #24 now includes a UTF-8 decoding fix for the Windows branch audit. Its focused test and the live dry-run passed. Other worktrees remain untouched.
- Research and adoption priorities are in `docs/ECOSYSTEM_RESEARCH.md`. No external source, patches or assets were copied. Public game release remains blocked by the documented legal gate.

Next: validate the statue save and cold reload with rc.4, then review PR #17 and its CI. Continue the remaining slices in the documented order.

## Branch governance adoption — 2026-12-07

Docs/config candidate from development `1cf96c3d7257d2e13f6bb7c10edfc69db13827e4`. Retain master, active slice PRs #17/#23 and all existing gates; no code or release changes. Review exact candidate CI before development integration; rollback by reviewed revert. No settings or refs removed.


## Read-only validator adoption

Source: CHAD `06bcd5f3694ee05420798760f80ec03824482c86`; previous candidate `fb1db781b9f103ad13ec46476efdb03c1f6f35cf`. Existing CI runs contract tests; no new workflow, permissions, cleanup or runtime change. Exact-head CI pending. Rollback by reviewed revert.


## Consumer fixture compatibility

The common validator is unchanged. Adapt unit-test fixtures to local master publication, permitted prefixes and configured exceptions. Keep all seven assertions and existing checks. New-head CI pending.

## Branch budget consolidation — 2026-12-14

Owner requested three to four total branches. PR #24 is reused to enforce the advisory two-topic/four-ref budget, record the five exact squash tree equivalence proofs, and add read-only squash reporting. Existing runtime drafts #17/#25/#23 have green exact-head CI but require owner acceptance and sequential integration; no new feature work. No ref deletion or master change. Fresh CI and review for this updated PR are required. See docs/BRANCHES.md for the ordered closure plan.

## Integration checkpoint

PR #24 merged into development at `4251ad2`. The local development ref matches origin. The F1 branch now includes that base. Both histories were preserved in HANDOFF and ROADMAP during the merge. After building the excluded upstream test targets, Windows CTest passed 44/44. SRAM, audit encoding and governance tests passed; repository audit reported zero violations.

The #24 original tip is archived in `.local-build/branch-archive/pr24-05c8a8b.bundle`. Follow the newly integrated branch policy for future cleanup. PR #17 still requires the owner gameplay checks. The public game release remains gated.
## External Aria recomp review checkpoint — 2026-12-19

Read-only review completed on branch `feature/cdos-f1-menu` at `ba9bbc1`; no project source or assets from the external repository were imported. The live `sergiomanzur/ariaOfSorrow-recomp` release is still `v0.9.3` (`ae0ec3e`); GitHub API reports no root license. Reuse regression scenarios and packaging practices only; implement independently against our pinned sources and keep claims evidence-local. Full findings: `logs/verification/2026-12-19-aria-external-review/analysis.md` (local/ignored).

This review does not clear the legal/distribution gate in `docs/DEFINITIVE_RELEASE.md`, does not authorize a release, and does not change the current CDOS slice ordering. When resuming implementation, continue the currently authorized slice and refresh branch/PR state first. The public game release and RecompLauncher publication remain out of scope until their gates are met; do not publish to RecompLauncher.

## Goal checkpoint — branch, PR and release state — 2026-12-19

Objective remains: synchronize local/GitHub refs and PRs, finish requested release configuration, update project docs/homepage to house style, and publish a GitHub game release when every project gate passes. RecompLauncher publication is explicitly excluded by the owner.

Live audit: `development` local/remote `4251ad2`; `feature/cdos-f1-menu` local/remote `ba9bbc1`; `feature/cdos-controls` `239ce3c`; `feature/cdos-sdlgpu` `fcaf45a`; `master` `1a64100`. PR #17 is open draft, CLEAN, 9/9 checks passing. PR #23 controls and #25 graphics are open drafts, DIRTY against stale development; preserve slice order and do not sync/rebase them until #17 is accepted. Seven local worktrees exist, with uncommitted WIP in audio (`C:\Users\Desktop\.codex\worktrees\aria-audio`), mods (`...\aria-mods`) and launcher (`...\aria-launcher`); do not switch their branches, clean, reset, rebase or delete files/refs. Controls has local ignored build output; integration worktree is detached. Full command snapshot is in current session output; refresh before any mutation.

`gh release list` reports no published release. `release/` contains notes only for rc.2–rc.4; candidate package is local under `.local-build`, not a GitHub asset. The definitive acceptance contract still says Legal=Blocked and Build/Native/Campaign/Save/Display/Input-audio/UX/Distribution=Pending; statue SRAM/cold-restart, physical input, campaign, package/legal clearance remain unverified. Do not create a public executable release until those blockers close. Keep the local rc.4 test candidate available and RecompLauncher untouched. A disposable Windows launch of a copy under `.local-build/ui-review-rc4` reached the ROM picker with no SDL2 error, but the UI automation could not activate the dialog; no F1 visual evidence was obtained. Record: `logs/verification/2026-12-19-f1-visual-smoke/verification.md` (local/ignored).

Next resume: first get the F1 build window targetable and capture the menu at a reproducible state to assess the explicit CDOS appearance requirement; this is an implementation/review item, separate from owner-run physical gameplay/control tests reserved for the end. The implementation order in `docs/CDOS_PARITY.md` is 1,3,2,5,4,6 (controls next after F1); `docs/BRANCHES.md` separately records integration order #17, #25, #23 after owner acceptance. Follow the user's more recent sequencing preference for implementation, preserve the documented integration gate, and reconcile only if an actual merge depends on it. Preserve all uncommitted audio/mods/launcher work. Refresh usage and GitHub state before any long step. No refs were mutated in this checkpoint.

## Handoff — 2026-12-21, PR synchronization

- Goal: synchronize the open PRs and local/GitHub state, then consolidate to `main`, `development` and `tests`. The user authorized merging the open PRs and specifically deferred visible/performance measurements to their final test. Do not open the game or RecompLauncher.
- Current development is `e456f6f` after PR #17 merged by squash. On `feature/cdos-sdlgpu`, the local staged merge incorporates `origin/development`; conflicts in workflow, CMake, runtime-menu adaptation, settings rows and docs have been resolved. The `.serena/` directory remains untracked and must be preserved.
- Validation on the merged source: `python scripts/build_local.py --generator Ninja --rom <private USA ROM> --build-dir .local-build\integration-preflight-25 --jobs 4` built and linked `aria_recomp.exe`; its selected CTest set passed 13/13 and Python suites passed 5/5, 8/8, 1/1, 3/3, 5/5, 3/3, 4/4. Reconfigured with workspace DXC 1.10.2611 and `ARIA_REQUIRE_SDL3_GPU=ON`; DXIL/SPIR-V shader generation and `aria_recomp`, `aria_gpu_runtime_smoke` and shader test targets built. Focused CTest passed 8/8. No executable was launched.
- Independent review of the staged merge found no P0–P2 regressions. A hidden D3D12 runtime smoke produced no output or completion within 60 seconds and was interrupted; the sequential Vulkan invocation was not reached. D3D12/Vulkan startup/presentation is not verified. F1 visual fidelity, physical controls, game-state/save flows and 1080p/4K performance are still owner-run final checks.
- Next command: `git status --short --branch; git diff --cached --check`. Then create the normal merge commit on `feature/cdos-sdlgpu`, push it without force, wait for and verify CI on the exact head, update PR #25's description with observed evidence, and merge using `--match-head-commit`. Next synchronize `feature/cdos-controls` with the new `development` head. Preserve dirty audio/mods/launcher worktrees and the unique `integration/f1-controls` ref until each slice is reviewed and integrated.
- Branch migration is not yet done: remote default is still `master`, only `master` and `development` are protected, and there is no `main` or `tests`. Once all slices are integrated, update docs/workflows/rulesets, create/sync `main` and `tests`, verify local and remote refs, and only then remove old/topic refs. Do not claim the three-branch state until this is confirmed.

## Usage stop checkpoint — 2026-12-19

Codex usage reached 88% of the 300-minute window. The owner then requested saving progress and finishing later. Current root branch remains `feature/cdos-f1-menu` at `ba9bbc1`, with local documentation changes in `HANDOFF.md`, `ROADMAP.md`, and `docs/RECOMPLAUNCHER.md`; `.serena/` remains untracked. All seven worktrees and their existing changes are preserved. A disposable F1 copy exists at `.local-build/ui-review-rc4`; its `aria_config.ini` now points at the USA ROM and a separate empty save directory. Relaunch still showed the native ROM picker. The owner pressed Escape during a fresh CUA attempt; the tool reported that Computer Use was stopped. A subsequent process inventory returned no `aria_recomp.exe`, so the test process is closed. No ROM boot, save, or menu capture occurred. Do not claim the window test passed.

Latest live GitHub snapshot: #17 `CLEAN`/draft at `ba9bbc1`; #23 and #25 `DIRTY`/draft at their existing heads; no game release. No branch, PR, tag, release, launcher entry, or published asset was changed. The owner explicitly asked to save progress and finish later; goal is paused. First resume: recheck usage and `git status`, inspect the configuration in `.local-build/ui-review-rc4`, then launch a fresh isolated runtime with a direct ROM argument (or fix why `romPath` is ignored) and capture the F1 menu before declaring slice 1 visually verified. Preserve physical gameplay/control checks for the owner's final pass. Public release remains blocked by the definitive legal/distribution and runtime gates; RecompLauncher remains untouched.

## Synchronization and documentation checkpoint — 2026-12-19

Owner resumed the task with a clear constraint: organize and synchronize local/GitHub refs and PRs, update project documentation and homepage, prepare release configuration, and do not open the game in this stage. No game process or window was started.

Live heads are synchronized for all three open slice PRs: #17 `ba9bbc1` (draft/CLEAN, nine checks green), #23 `239ce3c` (draft/DIRTY; PR base SHA `1cf96c3`), and #25 `fcaf45a` (draft/DIRTY; PR base SHA `1cf96c3`). Local/remote `master` is `1a64100`; `development` is `4251ad2`. PR #24 is merged. Five remote heads remain over the normal branch budget. Policy bars new topics until owner-controlled cleanup, and agents must not delete refs.

The public homepage is already updated: PR #26 merged its house-style README into `master`, and the Roadmap link targets `development/ROADMAP.md`. Updated `docs/BRANCHES.md` and `docs/CDOS_PARITY.md` to record current PR states, corrected the SDL_GPU PR mapping and clarified which local checks belong to the older F1 head. Removed incorrect `origin/development` upstream tracking from local-only audio, mods, and launcher branches; preserved their worktrees and all changes.

The documentation edits were committed as `13d67ca` and pushed to the existing PR #17. That push synchronized the branch, and GitHub queued/refreshed its nine checks; the live result must be checked before integration. The homepage needs no additional PR. Do not rebase #23/#25 before their approved integration order, do not clean/rebase/push the audio/mods/launcher WIP, and do not delete refs.

Release and launcher gates remain open: no GitHub release/package is published; legal clearance and multiple runtime/device acceptance items remain pending. Keep rc.4 private and do not publish it to RecompLauncher. The existing local launcher library entry remains rc.3. No Play action is authorized or performed.

Next step: refresh PR #17's head and checks after the documentation push; preserve the current CI run and leave the PR open/draft. Do not merge the PR, create or delete refs, publish a release, or launch the game in this stage.

## PR metadata synchronization checkpoint — 2026-12-19

Verified PR #17 at head `7ee4db9`: all nine GitHub checks pass and the PR is CLEAN/draft. Updated its description to distinguish those checks from the prior local Windows CTest 44/44 at `2ab0e4d`, and to state that menu capture and owner gameplay checks remain pending.

Updated descriptions on #23 and #25 with their original base (`1cf96c3`), current development (`4251ad2`), synchronized local/remote topic heads, and DIRTY integration state. Both remain draft; no branch commits, rebases, merges, or game launches occurred. No GitHub release exists. `git diff --check` passed for the preceding docs update. The next docs-only checkpoint is being recorded in this branch; after its push, verify the refreshed PR #17 CI before any integration.

## Usage stop checkpoint — 2026-12-21 (controls integration)

Primary Codex usage reached 84% of the 300-minute window. Stop implementation at this point. The controls integration is prepared locally but not committed or pushed. Worktree `C:\Users\Desktop\.codex\worktrees\aria-controls\caos-gba-recomp` is on `feature/cdos-controls` at `239ce3c`; `origin/development` is `e1379a4` (PR #25 merged after the prior checkpoint). The development merge is resolved and staged, with the compact mouse-capture fix currently unstaged in `cmake/AriaRuntimeMenu.cmake` and `tests/test_native_menu.cpp`. Preserve `.local-build-host/`, `.serena/` and untracked `audit-gemini.md`.

The capture bug was caused by selected-row auto-scroll moving the Controls content out of the child viewport while a mouse binding was being captured. The renderer now suppresses that reveal while capture is active and hides the redundant glyph table during capture. NativeMenuTest asserts the capture target has positive area, is within the 480x320 viewport, and resets after cancellation. Build linked `aria_recomp.exe`; focused integration CTest passed 9/9; all project CTest executables built locally passed 22/22; Python unittest discovery passed 38/38. A broad CTest invocation also listed 27 upstream `gbarecomp` tests as Not Run because those third-party executables were not built in this configuration. `pytest` is unavailable in the environment. Independent review found no P0-P2 findings. No game window was opened and no physical controls/backend GPU test was done.

GitHub PR #23 remains open/draft with old checks from its pre-integration head; do not treat those checks as validation of this merged state. First resume: check usage, then run `git status --short --branch; git diff --check; git diff --cached --check` in the controls worktree. Review the staged and unstaged resolution, stage only the intended tracked merge, commit normally, push without force, wait for exact-head CI and verify it. Update PR #23 evidence, mark ready, then merge with an exact head-SHA guard. After merging, fast-forward local development and prune only the safely integrated topic ref.

Next slices remain audio, mods and launcher; their dirty worktrees are preserved and have not been integrated. The requested final state of exactly `main`, `development`, `tests` is not reached: GitHub still uses `master` as default and branch rules, and local/remote refs need a deliberate migration only after all slices are safely integrated. Preserve all three WIP worktrees. Leave real-window/device and 1080p/4K measurements for the owner's final test, and do not open RecompLauncher or publish a release.
