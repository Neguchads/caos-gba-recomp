# Castlevania: Aria of Sorrow — Recompiled

<p align="center"><img src="assets/readme/hero.svg" width="100%" alt="Castlevania: Aria of Sorrow — Recompiled"></p>

<p align="center">
<a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/host-ci.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/host-ci.yml/badge.svg?branch=development" alt="Host CI"></a>
<a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/runtime-ci.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/runtime-ci.yml/badge.svg?branch=development" alt="Runtime CI"></a>
<a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/security-audit.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/security-audit.yml/badge.svg?branch=development" alt="Security audit"></a>
<a href="https://github.com/Neguchads/caos-gba-recomp/pulls"><img src="https://img.shields.io/badge/Development-Review-8b2c43?style=for-the-badge" alt="Development review"></a>
</p>

Independent, unofficial native PC recompilation of **Castlevania: Aria of Sorrow (GBA, USA)** using static ARM7TDMI translation and the pinned GBARecomp runtime. Original gameplay first; optional graphics, accessibility and quality-of-life enhancements are separate.

[Features](#features) · [How to play](#how-to-play) · [F1 menu](#native-settings-menu) · [Development status](#development-status) · [Contribute](#community-contributions) · [Credits and legal](#credits-and-legal)

> Development candidate. Windows and Linux host tests and synthetic AOT desktop linkage passed. Real-ROM gameplay, campaign completeness and legal distribution clearance remain open. No playable release is offered here.

## Features

| Area | Scope |
| --- | --- |
| Native execution | Private AOT generation/cache, exact USA ROM verification, static coverage oracle |
| Graphics | Native 240×160, experimental adaptive widescreen and optional HD presentation |
| Interface | Native F1 settings, search, Gothic/Tech/High Contrast themes and read-only developer diagnostics |
| Storage | Isolated profiles, explicit save paths, atomic writes and experimental local area checkpoints |
| Gameplay | Optional loadouts, assist tools and cheats; real gameplay parity pending |
| Content | Experimental profile-local HD background import; full mod manager, translations and music replacement remain pending |
| Audio | Host audio evidence and native mixer/clock tests; device and soundtrack parity pending |
| Launcher | Local RecompLauncher manifest and staging; application acceptance pending |
| Platforms | Windows and Linux synthetic builds verified; Steam Deck and Android unverified |

## How to play

Use your own legal 8 MiB USA v1.0 GBA dump (SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`). Install Git, Python 3.11+, CMake 3.20+, Ninja, GCC/MinGW64 and SDL2 development libraries. The optional SDL3 GPU graphics path also needs SDL3 3.4+ development headers, DXC 1.8+ for DXIL/SPIR-V shader builds, and the SDL2-compat runtime with its matching SDL3 runtime DLLs.

```sh
git clone --recurse-submodules -b development https://github.com/Neguchads/caos-gba-recomp.git
cd caos-gba-recomp
python scripts/build_local.py --generator Ninja --rom "/path/to/game.gba" --launch
```

The generated game code remains local. Add `--save-path /private/game.sav` to isolate battery saves. See [technical build guide](docs/BUILD.md) and [acceptance scenarios](docs/LOCAL_SCENARIOS.md).

To require the optional GPU path during CMake configuration, set `ARIA_REQUIRE_SDL3_GPU=ON`; configuration then fails if SDL3 headers or DXC are missing. A build that omits those dependencies keeps the legacy renderer and disables the SDL3 GPU rows.

## Native settings menu

The current F1 candidate follows the CDOS menu's compact header, single scrollable content panel, cyan section headings, crimson selection, left tab rail and controller-hint footer while keeping the GBA's eight tabs and ten state slots. It includes live EN/PT-BR settings, per-slot save/load, SRAM tools, F12 capture, focus pause/mute, RAM editing and quick cheat profiles. The Windows MinGW build and all 44 CTest cases pass on the current local changes; visual inspection in the real game window and physical/gameplay checks remain for the end-of-roadmap owner test. See the detailed [visual contract and acceptance checks](docs/superpowers/specs/2026-12-09-cdos-f1-menu-port.md) and [six-slice roadmap](docs/CDOS_PARITY.md).

F1 opens or closes settings when the UI is available. Esc and controller Guide retain their existing menu behavior. Ctrl+F1 loads slot 1; Shift+F1 saves slot 1; F2–F9 load their respective slots, with Shift to save. The engine's built-in controls remain tied to existing callbacks. This work does not translate game ROM text or claim the SDL3/D3D12/Vulkan graphics slice.

[UI design and implementation contract](docs/UI_DESIGN_SYSTEM.md)

## Development status

<a href="quality/features.json"><picture><source media="(prefers-color-scheme: dark)" srcset="assets/dashboard/project-status-dark.svg"><img src="assets/dashboard/project-status.svg" alt="Project status evidence dashboard" width="880"></picture></a>

<details><summary>View individual subsystem cards</summary>

<picture><source media="(prefers-color-scheme: dark)" srcset="assets/dashboard/subsystems-dark.svg"><img src="assets/dashboard/subsystems.svg" alt="Subsystem evidence" width="880"></picture>

</details>

[Interactive project portal](docs/project-portal.html) (download/open locally) · [Feature catalog](quality/features.json) · [Progress data](quality/progress.json) · [Roadmap](ROADMAP.md) · [Handoff](HANDOFF.md) · [Release gates](docs/DEFINITIVE_RELEASE.md)

The dashboard is generated from the feature catalog. Build/host verification does not imply completed gameplay or release readiness.

## Help us expand the Castlevania recompilation ecosystem

| Advance Collection — GBA research | Dominus Collection — DS research |
| --- | --- |
| Circle of the Moon | [Dawn of Sorrow](https://github.com/Neguchads/cdos-nintendods-recomp) |
| Harmony of Dissonance | Portrait of Ruin |
| Aria of Sorrow | Order of Ecclesia |

The other titles are research interests, not announced releases. No expansion is in scope for this consolidation.

## Community contributions

Contributions to testing, documentation, reverse engineering, performance, accessible UI, translations and local mod support are welcome. Use [pull requests](https://github.com/Neguchads/caos-gba-recomp/pulls); issues are currently disabled on this fork. Follow [governance](GOVERNANCE.md) and use `development` for integration.

## Credits and legal

- [GBARecomp](https://github.com/sergiomanzur/gbarecomp) — pinned static recompilation and GBA runtime; PolyForm Noncommercial 1.0.0, not OSI open source.
- [recomp-ui](https://github.com/RetroPortingToolKit/recomp-ui) — native UI; pinned revision MIT (see release gates).
- [cvaos](https://github.com/testyourmine/cvaos) — MIT reverse-engineering reference.
- [Dawn of Sorrow Recomp](https://github.com/Neguchads/cdos-nintendods-recomp) — visual and feature-assurance reference.

The game belongs to its rights holders. No commercial ROM, BIOS, generated game code or extracted game assets are included in this development tree. Historical git objects and root project licensing require separate review; no permission to redistribute is implied. Original geometric banner artwork created for this project.

### Shared ecosystem enhancements

Opt into local incremental AOT generation with `--reuse-aot`; the private cache is verified by content hashes and must never be uploaded. The F1 search field navigates directly to existing setting rows. See [ecosystem research and adoption plan](docs/ECOSYSTEM_RESEARCH.md), [build guide](docs/BUILD.md) and [state acceptance](docs/LOCAL_SCENARIOS.md).

For isolated playtests, see [local profiles and data-only HD packs](docs/LOCAL_PROFILES.md). Named profiles keep their own saves and settings; disposable sessions remove their private working directory on normal exit. Use only authorized assets.

Developer tools: [local RecompLauncher integration](docs/RECOMPLAUNCHER.md), [experimental area checkpoint bank](docs/DEV_TOOLS.md), [security policy](SECURITY.md). Local build only; no downloadable game package.

### Branch management

[Branch lifecycle and safe cleanup](docs/BRANCH_STRATEGY.md) · [Audio evidence](docs/AUDIO_EVIDENCE.md). Use development for contributions; master remains publication-only until release gates close.

## Consolidation status

The publication and development histories are joined in the consolidation candidate, keeping the latest generated evidence cards. See [consolidation audit](docs/CONSOLIDATION_AUDIT.md). Development remains the only source integration target. Master is the existing default branch (there is no main ref), not a playable release. Release gates remain open.
