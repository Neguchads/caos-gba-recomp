## Dawn of Sorrow feature parity

Approved on 2026-12-02. The graphics slice targets SDL3 SDL_GPU with D3D12/DXIL and Vulkan/SPIR-V. Each slice has a topic branch from the integrated development baseline and its own PR, with a handoff update and reproducible evidence. The repository's branch gate uses the feature/ prefix.

| Slice | Delivery | Acceptance |
|---|---|---|
| 1. F1 menu and local saves | Eight responsive tabs (Home, Display & Layout, HD Graphics, Audio, Controls, Mods & Campaigns, Cheats, Performance & Dev), live EN/PT-BR, vector input glyphs, ten state slots, 32 KiB SRAM import/export, F12 capture, focus pause/mute, bounded RAM editor and quick cheat profiles | Native window at multiple sizes, keyboard/controller navigation, restart with persisted locale, SRAM round-trip and invalid-size rejection with pre-write backup and SHA-256 |
| 2. HD-2D video | SDL3 SDL_GPU presenter and ImGui integration, brightness, contrast, saturation, gamma, temperature, vignette, sharpness, GDAPT, bloom, scanlines/CRT/LCD, 2x–6x scale, 0–10% safe area, four aspect modes, six presets, four sync modes, Pixellate, Pixel-AA, Bandlimited, MMPX, OmniScale and ScaleFX-Hybrid | Compare authentic frames and input pacing, verify D3D12 and Vulkan on physical devices, include 1080p and 4K frame-time measurements and backend failure diagnostics |
| 3. Controls | Primary/secondary keyboard, five mouse buttons and gamepad bindings, per-cell clear, clear all, restore defaults, Classic GBA and PC WASD/mouse presets, analog dead zone and glyph preview | Capture and UI focus tests, duplicate/clear handling, INI round-trip and real controller navigation |
| 4. Mods | Local IPS/BPS/xdelta loading, xdelta3 integration, three-way merge, conflicts, manual import slots, official-site and folder actions, isolated saves and opt-in seed mutator | Synthetic malformed, conflicting and clean cases, base hash unchanged, profile isolation and patched bytes reflected in native execution |
| 5. Audio and intro | Verified music IDs by track/area, global WAV/MP3/OGG jukebox, original SFX with only BGM muted, master/music/SFX/custom levels, optional Windows Media Foundation MP4 intro | Trace verified game symbols, compare SFX with replacement on/off, exercise stop/seek/end/error and missing startup media |
| 6. Launcher and scenario fixes | RecompLauncher manifest, standalone Windows launcher with project icon, scenario frame-count and generated BIOS corrections | Manifest coverage against runtime INI, offline Windows launch from another working directory, deterministic scenario regressions |

Use the pinned upstream adapters and the typed config. For mods, prove that changes reach compiled code or reject unsupported code-changing patches explicitly. Audit the workspace and staged files before pushing. Keep original game and third-party media local. DS dual-screen layouts, touch, 3D options, Slot-2 and DSV are outside this roadmap. The definitive release gate still applies.

Game text localization is deferred until a compatible local translation mod is identified. The language selector applies to the F1 interface.

### Slice 1 visual contract

The visual reference is `assets/screenshots/imgui-menu-f1.png` in the sibling CDOS project. Match its centered 1120×760 window at 1920×1080, compact crimson header, 220 px left rail, navy bordered panels, cyan section headings, crimson selected controls, rounded buttons, vertical scroll and separate controller-hint footer. The reference shows only Home; use the shared component style for Aria's other tabs.

Home order: session and language; quick state slots 1–5 as status-bearing rows with Save/Load; backup and F12 capture; additional SRAM import/export below. Keep slots 6–10 available through expansion and controller navigation. Aria retains eight tabs and its GBA-specific functions. See the [dated F1 port spec](superpowers/specs/2026-12-09-cdos-f1-menu-port.md) and the project [CDOS F1 parity skill](../.agents/skills/cdos-f1-parity/SKILL.md).

## Delivery status

Implementation and review order: 1, 3, 2, 5, 4, 6. Finish the implementation and available automated verification of each slice before starting the next. Keep owner-run device and gameplay checks in the PR and collect them at the end.

| Slice | Branch | Pull request | State |
|---|---|---|---|
| 1 | `feature/cdos-f1-menu` | [#17](https://github.com/Neguchads/caos-gba-recomp/pull/17) | Merged into `development` at `e456f6f` after exact-head CI (9/9) and a local Release build. Menu appearance, physical controls, focus transition/audio and gameplay/save checks remain owner-run at the end. |
| 2 | `feature/cdos-sdlgpu` | [#25](https://github.com/Neguchads/caos-gba-recomp/pull/25) | Merged into `development` at `e1379a4` after exact-head CI (9/9). The integrated Release build and focused GPU/F1/save tests passed locally. The hidden D3D12 smoke did not finish within 60 seconds and was stopped; Vulkan runtime smoke was not attempted. Visible output and 1080p/4K performance remain owner-run. |
| 3 | `feature/cdos-controls` | [#23](https://github.com/Neguchads/caos-gba-recomp/pull/23) | Synchronized locally with `development` at `e1379a4`; merge commit `ec09bb6` is pushed. The new GitHub CI ran build/tests successfully but the branch-policy gate failed because this tracking file was unchanged in the PR diff. This checkpoint updates it; rerun and verify CI on the next exact head before merge. Automated local build and tests pass; real-window/physical-controller acceptance remains owner-run at the end. |
| 4 | `feature/cdos-mods` | No PR | Local uncommitted work exists in the dedicated worktree; queued after slice 5. Preserve until its turn. |
| 5 | `feature/cdos-audio` | No PR | Local uncommitted work exists in the dedicated worktree; queued after slice 2. Preserve until its turn. |
| 6 | `feature/cdos-launcher` | No PR | Dedicated branch has local-only work and one local commit ahead of its recorded base; queued last. Its upstream tracking is misleading; preserve work and do not publish until a branch slot is available. |

Open each slice from the current development baseline and keep its implementation and evidence in its own PR. Governance is tracked separately in [#18](https://github.com/Neguchads/caos-gba-recomp/pull/18).

## SRAM regression follow-up

PR #17 corrects the read and verify IWRAM mappings discovered during the external project review. The Windows Release build, mapping regression and 600-frame live IWRAM check passed. The owner still needs to save at a statue, restart and load the slot using the new private candidate.

## Synchronization checkpoint — 2026-12-21

PR #17 is merged at `e456f6f`; PR #25 is merged at `e1379a4`. PR #23 is the active integration slice. Its local merge commit `ec09bb6` incorporates the current development base. The first exact-head CI passed host build/tests on Linux and Windows but the branch-policy gate rejected the PR because `docs/CDOS_PARITY.md` was unchanged in the PR diff; this update records the current state and must be followed by a fresh push and exact-head CI. Owner visual, physical input, gameplay and performance checks remain deferred until the complete feature set is assembled.
