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

## Delivery status

Implementation and review order: 1, 3, 2, 5, 4, 6. Finish the implementation and available automated verification of each slice before starting the next. Keep owner-run device and gameplay checks in the PR and collect them at the end.

| Slice | Branch | Pull request | State |
|---|---|---|---|
| 1 | `feature/cdos-f1-menu` | [#17](https://github.com/Neguchads/caos-gba-recomp/pull/17) | Current head `1125c049` passed CI 9/9. Menu and save implementation is ready; rendered visual parity and owner checks for physical input, focus/audio and in-game RAM writes remain pending for the end-of-roadmap playtest. |
| 2 | `feature/cdos-sdlgpu` | Pending implementation | Planned |
| 3 | `feature/cdos-controls` | [#23](https://github.com/Neguchads/caos-gba-recomp/pull/23) | The existing remote head `67002ec` passed CI 9/9. Follow-up review found SDL Guide was reserved for overlay control but accepted by the binding model; the correction rejects it in direct and INI bindings and labels it reserved. Updated local tree passed focused tests 4/4, host-only tests 12/12, branch-policy/security checks and repository audit. Commit/push and exact-head CI remain; physical-controller and real-window glyph checks stay for the final owner pass. |
| 4 | `feature/cdos-mods` | Pending implementation | Planned |
| 5 | `feature/cdos-audio` | Pending implementation | Planned |
| 6 | `feature/cdos-launcher` | Pending implementation | Planned |

Open each slice from the current development baseline and keep its implementation and evidence in its own PR. Governance is tracked separately in [#18](https://github.com/Neguchads/caos-gba-recomp/pull/18).
