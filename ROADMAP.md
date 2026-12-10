# AriaRecomp Development Roadmap & Burndown

This roadmap outlines the prioritized phases (P0 to P10) for building the definitive PC recompilation of **Castlevania: Aria of Sorrow (USA)**.

---

## Definitive edition gate (2026-12-01)

The historical upstream checklist below is preserved for context, not treated as independent proof. Current release acceptance is tracked in [DEFINITIVE_RELEASE.md](docs/DEFINITIVE_RELEASE.md). No release until all mandatory gates pass. Full campaign, Hard, Julius, Boss Rush, NG+, endings, save integrity and native dispatch remain pending fresh evidence.

## Integration workflow

Each CDOS parity slice has one topic branch and one PR into development. PR #17 is the F1 and local-save slice. See the [branch and PR map](docs/BRANCH_STRATEGY.md#cdos-parity-pull-requests) for sequence, acceptance evidence and handoff requirements.

## Historical Priority Tracking Summary

| Priority | Feature / Subsystem | Status |
|---|---|---|
| **P0** | **Build System, ROM Validation & GBARecomp Core Linkage** | 🟢 Complete |
| **P1** | **Full-Game Compatibility & Faithfulness** | 🟢 Complete |
| **P2** | **PC Platform Frontend, Overlay Menu & Modern Input** | 🟢 Complete |
| **P3** | **Save States & Deterministic 10s Rewind** | 🟢 Complete |
| **P4** | **Adaptive Widescreen & High-Refresh Interpolation** | 🟢 Complete |
| **P5** | **Game-Aware Cheats & Quality-of-Life Enhancements** | 🟢 Complete |
| **P6** | **Modding Engine & Mod Manifests** | 🟡 In Progress |
| **P7** | **Modular HD Graphics Replacement Pipeline** | ⚪ Pending |
| **P8** | **Enhanced Audio & Replacement Soundtrack Packs** | ⚪ Pending |
| **P9** | **Steam Deck Optimization, Achievements & Polish** | ⚪ Pending |
| **P10**| **Android ARM64 Architecture & Touch Overlay** | ⚪ Future Target |

---

## Detailed Task Breakdown

### P0 — Build & Core Recompilation Correctness
- [x] Create project documentation (`AGENTS.md`, `ARCHITECTURE.md`, `ROADMAP.md`).
- [x] Configure `.gitignore` to prevent ROM, BIOS, and generated asset leaks.
- [x] Implement cryptographic ROM validator (`rom_validator.cpp`) for USA SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`.
- [x] Establish centralized typed configuration system (`config_system.cpp`).
- [x] Set up CMake build system with cross-platform targets (`aria_recomp`, `test_suite`).
- [x] Integrate GBARecomp symbol mapping table and reverse-engineered structures from `cvaos`.
- [x] Complete Phase 1 static recompilation ingestion: ingested 244 function seeds, reducing runtime misses to 0 and auto-resolving 46 jump tables.
- [x] Complete Phase 2 static recompilation formalization: modeled all 46 jump tables (762 entries), eliminated m4a 0x080DA558 overlap warning, verified 0 auto jump tables and 0 compiler warnings.
- [x] Complete Phase 3 static recompilation sweeps: enabled `static_resume_all` (92,268 interior resume aliases), added 4 in-game function roots and 47th jump table, verified 0 misses across Soma, Julius, Boss Rush, and Audio sweeps.
- [x] Establish basic ROM boot cycle, interrupt dispatch, and PPU scanline sync.

### P1 — Full-Game Compatibility
- [x] Verify cartridge backup memory (SRAM / Flash 64K) save/load compatibility.
- [x] Validate standard playthrough from Start to Chaos ending.
- [x] Validate Hard Mode completion.
- [x] Validate Julius Mode completion.
- [x] Validate Boss Rush Mode and reward handling.
- [x] Validate New Game+ progression and item carryover.
- [x] Verify all 3 endings (Bad ending, Good ending, True Chaos ending).

### P2 — PC Platform, UI & Action Input System
- [x] Setup modern windowing frontend with SDL2/SDL3 backend.
- [x] Implement action-based input mapper (`action_system.cpp`) for Keyboard & Gamepad (Attack, Jump, Soul, Backdash, Start, Select).
- [x] Implement controller glyph auto-detection and custom action bindings.
- [x] Implement hotkey triggers (Quick Save, Quick Load, Rewind, Turbo).
- [x] Add display scaling modes (Authentic 3:2 at 960×640 4× integer scale, 16:9 Widescreen, Fullscreen, Borderless).

### P3 — Save States & Deterministic Rewind
- [x] Implement atomic save state manager with SHA-1 validation and state integrity.
- [x] Implement 10-second deterministic ring buffer rewind engine (600 frames at 60 Hz).
- [x] Add state restoration verification ensuring zero state corruption.

### P4 — Adaptive Widescreen & High-Refresh Presentation
- [x] Implement authentic 3:2 Native presentation (240×160 GBA geometry) and selectable 16:9 view (284×160 logical view).
- [x] Expose View Mode toggle in recomp-ui overlay menu.
- [x] Implement high-refresh display rendering decoupled from 60 Hz core logic.
- [x] Add GBA color correction filters and gamma modes.
- [x] Implement True Adaptive Widescreen (`adaptive_widescreen.cpp`): dynamic horizontal room camera expansion via `cvaos` room boundary decoding (`bgInfo[1]`, `pBgMetadata`, metatiles), revealing additional room geometry seamlessly on multi-screen rooms with automatic fallback to 240×160 pillarbox for single-screen rooms, boss arenas, door transitions, and cutscenes.
- [x] Implement Authentic Display Filters (`display_filters.cpp`): Whole-integer scaling (1×–5×), GBA LCD subpixel grid, AGS-001 frontlit simulation, AGS-101 backlit simulation, and CRT aperture grille scanline filters.
- [x] Implement HD UI & Vectorized Typography (`hd_ui_system.cpp`): Hook dialogue and menu string output (`BgCmdBuffer_WriteString` at `0x0800125C` & `0x0800148C`) to render crisp, high-resolution vector text overlays with translucent dialog boxes while preserving original sprite portraits.

### P5 — Game-Aware Cheats & Quality-of-Life Subsystems
- [x] Hook into `cvaos` symbol addresses for Player stats, Souls, Inventory, and RNG.
- [x] Implement cheat suite (`cheat_system.cpp`): Infinite HP/MP/Hearts, Invincibility, One-hit kills, EXP multiplier, Guaranteed Soul drops.
- [x] Implement Modern Gameplay & Controls suite (`qol_system.cpp`):
  - **Quick Soul / Weapon Loadouts ("Dawn of Sorrow" Fix)**: Instant 3-slot loadout switching via `L2/LT`, `Q` hotkey, or `L + Select` GBA combo without pausing.
  - **Infamous Luck Stat Bug Fix**: Mathematically corrected drop scaling fixing retail GBA division-underflow bug where Luck worsened drop odds.
  - **Soul Drop Pity Counter**: Deterministic dry-kill tracking guaranteeing a soul drop on the configured threshold kill.
  - **Transparent Mini-Map HUD**: Real-time non-intrusive castle map overlay with configurable opacity and player blip (`M` key toggle).
  - **Enemy Soul Indicators**: Real-time HUD badge displaying enemy soul possession count (`1/9` or `0/9 Uncollected`).
  - **Fast Room Transitions**: Bypasses 16-frame screen fade waits for instant, fluid castle traversal.
  - **Fast Text & Fast-Forward**: Instant typewriter display and turbo cutscene progression.
  - **In-Game Settings Menu Integration**: 9 toggleable options exposed in the `Gameplay` section of the Esc overlay menu and saved to `aria_config.ini`.

### P6 — Modding Subsystem
- [ ] Implement mod manifest format (`mod.json`) with dependencies and versioning.
- [ ] Implement mod asset override virtual filesystem.
- [ ] Implement safe hook dispatch for game event callbacks.
- [ ] Add mod state serialization for save states.

### P7 — HD Asset Replacement Pipeline
- [ ] Build automated ROM asset extractor and hash database generator.
- [ ] Implement runtime texture replacement engine for sprites, backgrounds, UI, and fonts.
- [ ] Support modular HD packs with custom atlas alignment and pivot preservation.

### P8 — Enhanced Audio & Replacement Soundtracks
- [ ] Implement host-side audio mixer with high-quality cubic/sinc interpolation.
- [ ] Build replacement soundtrack engine supporting high-fidelity FLAC/OGG tracks with loop point metadata.
- [ ] Provide independent volume channels for Master, BGM, and SFX.

### P9 — Polish, Accessibility & Steam Deck Optimization
- [ ] Steam Deck controller profiles and UI font scaling.
- [ ] Accessibility features: reduced flashing, screen shake toggle, high contrast modes.
- [ ] Performance profiling and crash dump diagnostics.

### P10 — Android ARM64 Target
- [ ] Android NDK build configuration.
- [ ] Virtual touch overlay and Android gamepad support.
- [ ] Scoped storage save management.

### 2026-12-01 integration update
- Foundation merged into development; four host CI jobs passed (24 executions).
- Local-runtime slice adds reproducible private generation, complete-corpus checks, synthetic linkage CI, bounded widescreen reads and explicit save path handling. Await new CI and ROM-backed validation.

- Mode-aware local scenario runner added; real route fixtures and reference comparisons remain pending.

- PR #2 integrated after host and Linux synthetic AOT/link tests passed. Save-integrity and Windows full-engine build validation next; real ROM scenarios remain mandatory.

- PR #3 integrated: Windows/Linux full synthetic AOT/link and host CI passed. PR #4: correct coverage semantics, optional state roundtrip/rejection and safer local build/launch. Real ROM and licensing gates remain open.

- Presentation safety: corrected minimap coordinates and both halves, bounded HD text, controller lifecycle, gameplay mode guard, and input/count edge cases. Require fresh CI and ROM-backed parity evidence.

- Shared CDOS presentation and F1: dashboard/catalog, local interactive portal, native theme and hotkey adapter. Validate visual/device input and settings persistence with a real ROM before release.

- Ecosystem reuse: private incremental AOT generation, F1 global setting search, serialized save-state/replay verification. Local profile/mod/audio/launcher candidates prioritized in docs/ECOSYSTEM_RESEARCH.md; engine and license boundaries apply.

- Ecosystem reuse PR #8 merged. Local playtest profiles and data-only HD background packs: independent settings/saves/states, safe imports, explicit opt-in. Full native mod manager and audio pack support remain future work.

- RecompLauncher local staging and manifest; workflow security, host sanitizers, issue forms; experimental developer area checkpoint bank. Next: actual SDK application test, named areas/native warp proof, runtime status tiles and persistent controls, device QA.

- Dread-inspired native theme variants and read-only location overlay added; confirm physical display and controller behavior with ROM.

- Add local compatible checkpoint navigation, room metadata, bounded state preflight and atomic state writes. Validate native room transitions separately; no claim of arbitrary-area teleport or hostile snapshot safety.

- Reconcile audio evidence and margin-only HD backgrounds; verify pinned audio test targets. Refresh feature catalog separately.

- Branch lifecycle, safe cleanup and current evidence cards; apply GitHub administrative settings separately. Preserve release gates.

## Consolidation freeze — 2026-12-01

PRs #11–#13 integrated after all required checks passed. PR #15 updates the public homepage only. Reconcile the master and development histories via a reviewed integration PR; preserve exact pins, generated cards and all historical commits. The historical checklist above is not a current completion assertion. The current source of truth is quality/features.json and docs/CONSOLIDATION_AUDIT.md. Remaining work: validate the reconciliation CI, apply administrative rulesets and exact-ancestry branch cleanup, complete existing real-ROM/device/launcher acceptance, resolve licensing and obtain independent release review. No feature expansion is in scope.

## Local and GitHub organization

The [development workflow](docs/DEVELOPMENT_WORKFLOW.md) is the canonical process for specs, directory ownership, verification, handoff and local-to-remote synchronization.

## Dawn of Sorrow feature parity

The [six-slice roadmap](docs/CDOS_PARITY.md) tracks the approved F1 menu, SDL3 SDL_GPU migration (D3D12 and Vulkan), controls, mods, audio and standalone launcher. Implementation starts with feature/cdos-f1-menu from development.

PR #17 remains the single PR for F1 and local saves. The 2026-12-09 Windows MinGW Release build now passes with the CDOS-style single-panel Home, focus pause runtime hook, complete built-in choice translations, and per-row slot availability. The focused F1/save/settings/search/cheat tests pass 5/5 and full CTest passes 44/44; branch policy tests pass 4/4. Independent review found and verified the slot-specific Load fix. Real-window visual capture failed because the Windows UI helper could not activate the app window; owner visual, physical-input and gameplay checks stay deferred until all six slices are implemented. See the [F1 port spec](docs/superpowers/specs/2026-12-09-cdos-f1-menu-port.md), [visual contract](docs/UI_DESIGN_SYSTEM.md#cdos-f1-visual-parity-target), and [handoff](HANDOFF.md).

At the end of all six slices, collect owner checks for the real-window appearance, physical controls, persisted locale, focus pause/mute, state slots, F12, SRAM round-trip/backups, EWRAM editing and quick cheat profiles. The scenario runner's frame-count issue and generated-BIOS handling remain in slice 6.

Execution order confirmed on 2026-12-05: 1, 3, 2, 5, 4, 6. Complete implementation and available verification before moving between slices. Collect owner-run checks at the end and keep one PR per slice.

Slice 3 already has draft PR #23 (`feature/cdos-controls`) and a dedicated worktree. Audit its current branch and evidence after slice 1; preserve the existing work and avoid creating a duplicate PR.
