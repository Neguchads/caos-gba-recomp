# Castlevania: Aria of Sorrow — Recompiled

<p align="center">
  <img src="assets/readme/hero.svg" alt="Castlevania: Aria of Sorrow — Recompiled" width="100%">
</p>

<p align="center">
  <a href="https://github.com/Neguchads/caos-gba-recomp/tree/development"><img src="https://img.shields.io/badge/Development-active-8b2c43?style=for-the-badge" alt="Active development branch"></a>
  <a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/host-ci.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/host-ci.yml/badge.svg?branch=development" alt="Development host CI"></a>
  <a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/runtime-ci.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/runtime-ci.yml/badge.svg?branch=development" alt="Development runtime CI"></a>
  <a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/security-audit.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/security-audit.yml/badge.svg?branch=development" alt="Development security audit"></a>
</p>

<p align="center">
  <a href="https://github.com/Neguchads/caos-gba-recomp/pulls"><img src="https://img.shields.io/badge/Contribute-pull%20requests-5865F2?style=for-the-badge" alt="Contribute through pull requests"></a>
  <a href="ROADMAP.md"><img src="https://img.shields.io/badge/Roadmap-six%20parity%20slices-34495E?style=for-the-badge" alt="Six-slice roadmap"></a>
</p>

An independent, unofficial native PC recompilation of **Castlevania: Aria of Sorrow (Game Boy Advance, USA)** using static ARM7TDMI translation and the pinned GBARecomp runtime. The project aims to preserve original gameplay while keeping optional PC enhancements separate.

[Features](#project-scope) · [Build locally](#build-locally) · [Development status](#development-status) · [Documentation](#documentation) · [Contribute](#community-contributions) · [Legal](#credits-and-legal)

> **Development preview:** active work and review happen on [`development`](https://github.com/Neguchads/caos-gba-recomp/tree/development). Host tests and synthetic desktop linkage pass. Full ROM-backed gameplay, campaign coverage and distribution clearance remain open. There is no public playable download or RecompLauncher listing.

## Project scope

| Area | Current direction |
| --- | --- |
| Native execution | Local AOT generation, ROM identity checks and static coverage evidence |
| F1 menu and saves | CDOS-style settings layout, local save tools and quick gameplay controls; owner runtime checks remain |
| Graphics | Native GBA presentation, with experimental widescreen and HD work under review |
| Controls | Live keyboard, mouse and gamepad remapping in the F1 menu; physical-controller checks remain |
| Mods and audio | Local patch and soundtrack work is experimental and still under review |
| Launcher | A local RecompLauncher candidate is staged for developer testing; no public package is offered |
| Platforms | Windows and Linux synthetic builds are verified; real gameplay and other platforms are unverified |

The project tracks each feature against reproducible acceptance scenarios. Build success alone does not establish gameplay parity or release readiness.

## Build locally

Use your own legally obtained **USA v1.0 GBA dump**, 8 MiB, SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`. Install Git, Python 3.11+, CMake 3.20+, Ninja, GCC/MinGW64 and SDL2 development libraries.

```sh
git clone --recurse-submodules -b development https://github.com/Neguchads/caos-gba-recomp.git
cd caos-gba-recomp
python scripts/build_local.py --generator Ninja --rom "/path/to/your/game.gba" --launch
```

Generated game code stays on your machine. Add `--save-path "/private/game.sav"` to select a battery-save path. See the [build guide](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/BUILD.md) and [local acceptance scenarios](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/LOCAL_SCENARIOS.md).

## Development status

<a href="https://github.com/Neguchads/caos-gba-recomp/blob/development/quality/features.json">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/dashboard/project-status-dark.svg">
    <img src="assets/dashboard/project-status.svg" alt="Development evidence dashboard" width="880">
  </picture>
</a>

[Feature catalog](https://github.com/Neguchads/caos-gba-recomp/blob/development/quality/features.json) · [Roadmap](https://github.com/Neguchads/caos-gba-recomp/blob/development/ROADMAP.md) · [Release gates](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/DEFINITIVE_RELEASE.md)

The public `master` branch is documentation-only while the project works through independent review, legal clearance and ROM-backed acceptance. Its history retains an older runtime snapshot; it is not the active development source.

## Documentation

| Players and testers | Developers |
| --- | --- |
| [Build and local setup](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/BUILD.md) | [Development workflow](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/DEVELOPMENT_WORKFLOW.md) |
| [Local acceptance scenarios](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/LOCAL_SCENARIOS.md) | [CDOS parity roadmap](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/CDOS_PARITY.md) |
| [Save and profile guide](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/LOCAL_PROFILES.md) | [RecompLauncher developer guide](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/RECOMPLAUNCHER.md) |
| [Feature status dashboard](https://github.com/Neguchads/caos-gba-recomp/blob/development/quality/features.json) | [Branch and PR policy](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/BRANCH_STRATEGY.md) |

## Help expand the Castlevania recompilation ecosystem

| Advance Collection — GBA research | Dominus Collection — DS research |
| --- | --- |
| Circle of the Moon | [Dawn of Sorrow](https://github.com/Neguchads/cdos-nintendods-recomp) |
| Harmony of Dissonance | Portrait of Ruin |
| Aria of Sorrow | Order of Ecclesia |

These are research interests, not announced releases or commitments.

## Community contributions

Testing, documentation, performance, accessible UI, translations, reverse engineering and local mod support are welcome. Use [pull requests](https://github.com/Neguchads/caos-gba-recomp/pulls), target `development`, and follow the [governance guide](https://github.com/Neguchads/caos-gba-recomp/blob/development/GOVERNANCE.md). Issues are currently disabled on this fork.

## Credits and legal

- [GBARecomp](https://github.com/sergiomanzur/gbarecomp) — pinned static recompilation and GBA runtime, under PolyForm Noncommercial 1.0.0.
- [recomp-ui](https://github.com/RetroPortingToolKit/recomp-ui) — native UI; see the release-gate review for pinned terms.
- [cvaos](https://github.com/testyourmine/cvaos) — MIT reverse-engineering reference.
- [Dawn of Sorrow Recomp](https://github.com/Neguchads/cdos-nintendods-recomp) — feature and presentation reference.

This is a fan project, not affiliated with Konami. The game, characters, marks and proprietary assets remain with their rights holders. Do not distribute ROMs, BIOS files, generated game code or unauthorized assets. The repository's complete licensing and historical asset review remains open; this page grants no redistribution permission.
