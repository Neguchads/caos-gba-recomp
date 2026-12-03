# Castlevania: Aria of Sorrow — Recompiled

<p align="center"><img src="assets/readme/hero.svg" width="100%" alt="Castlevania: Aria of Sorrow — Recompiled"></p>

<p align="center">
<a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/host-ci.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/host-ci.yml/badge.svg?branch=development" alt="Development host CI"></a>
<a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/runtime-ci.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/runtime-ci.yml/badge.svg?branch=development" alt="Development runtime CI"></a>
<a href="https://github.com/Neguchads/caos-gba-recomp/tree/development"><img src="https://img.shields.io/badge/Development-Source-8b2c43?style=for-the-badge" alt="Active development source"></a>
<a href="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/security-audit.yml"><img src="https://github.com/Neguchads/caos-gba-recomp/actions/workflows/security-audit.yml/badge.svg?branch=development" alt="Development security audit"></a>
</p>

Independent, unofficial native PC recompilation of **Castlevania: Aria of Sorrow (Game Boy Advance, USA)** using static ARM7TDMI translation and the pinned GBARecomp runtime. Original gameplay first; enhancements are optional.

[Features](#features) · [How to build](#how-to-build) · [F1 menu](#native-settings-menu) · [Development status](#development-status) · [Contribute](#community-contributions) · [Credits and legal](#credits-and-legal)

> **Active development is on [development](https://github.com/Neguchads/caos-gba-recomp/tree/development).** The default master branch retains the historical upstream runtime snapshot. This landing-page update is documentation only, not a game release or promotion of development code. No playable release is offered here.

## Features

| Area | Development scope |
| --- | --- |
| Native execution | Private AOT generation/cache, exact USA ROM identity and static coverage oracle |
| Graphics | Native 240×160, experimental adaptive widescreen and HD presentation |
| Interface | Native F1 settings, search, Gothic/Tech/High Contrast themes and read-only developer diagnostics |
| Storage | Isolated profiles, explicit save paths, atomic writes and experimental local area checkpoints |
| Gameplay | Optional loadouts and assist tools; ROM-backed gameplay parity pending |
| Content | Experimental profile-local HD background import; full mod manager, translations and music replacement remain pending |
| Audio | Host audio evidence and native mixer/clock tests; device and soundtrack parity pending |
| Launcher | Local RecompLauncher manifest and staging; application acceptance pending |
| Platforms | Windows and Linux synthetic builds verified; Steam Deck and Android unverified |

## How to build

Use a legally dumped **USA v1.0 8 MiB ROM**, SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`. Install Git, Python 3.11+, CMake 3.20+, Ninja, GCC/MinGW64 and SDL2 development libraries.

```sh
git clone --recurse-submodules -b development https://github.com/Neguchads/caos-gba-recomp.git
cd caos-gba-recomp
python scripts/build_local.py --generator Ninja --rom "/path/to/game.gba" --launch
```

The generated game code remains local. Add `--save-path /private/game.sav` to isolate battery saves. See [local acceptance scenarios](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/LOCAL_SCENARIOS.md) and [release gates](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/DEFINITIVE_RELEASE.md).

## Native settings menu

The shared design uses Dear ImGui / recomp-ui and SDL2. The F1 implementation adds gothic setting cards, responsive descriptions and focus indicators while retaining existing runtime setting callbacks. F1 toggles the menu, Ctrl+F1 loads slot 1, Shift+F1 saves slot 1, and F2–F9 retain their existing slots. Consult [PR #6](https://github.com/Neguchads/caos-gba-recomp/pull/6) for integrated changes and [UI design](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/UI_DESIGN_SYSTEM.md) for the current contract. Actual visual, input and gameplay testing with the real ROM remain required.

## Development status

<a href="https://github.com/Neguchads/caos-gba-recomp/blob/development/quality/features.json"><picture><source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/Neguchads/caos-gba-recomp/development/assets/dashboard/project-status-dark.svg"><img src="https://raw.githubusercontent.com/Neguchads/caos-gba-recomp/development/assets/dashboard/project-status.svg" alt="Feature evidence dashboard" width="880"></picture></a>

<details><summary>View subsystem evidence cards</summary>

<picture><source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/Neguchads/caos-gba-recomp/development/assets/dashboard/subsystems-dark.svg"><img src="https://raw.githubusercontent.com/Neguchads/caos-gba-recomp/development/assets/dashboard/subsystems.svg" alt="Subsystem evidence cards" width="880"></picture>

</details>

[Interactive project portal](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/project-portal.html) (download/open locally) · [Feature catalog](https://github.com/Neguchads/caos-gba-recomp/blob/development/quality/features.json) · [Progress data](https://github.com/Neguchads/caos-gba-recomp/blob/development/quality/progress.json) · [Roadmap](https://github.com/Neguchads/caos-gba-recomp/blob/development/ROADMAP.md) · [Handoff](https://github.com/Neguchads/caos-gba-recomp/blob/development/HANDOFF.md)

These cards and catalog follow the active development branch. They record documented scope, not release readiness or full game verification. The active branch owns the generator and catalog.

## Help us expand the Castlevania recompilation ecosystem

| Advance Collection — GBA research | Dominus Collection — DS research |
| --- | --- |
| Circle of the Moon | [Dawn of Sorrow](https://github.com/Neguchads/cdos-nintendods-recomp) |
| Harmony of Dissonance | Portrait of Ruin |
| Aria of Sorrow | Order of Ecclesia |

The other titles are research interests, not announced releases or official collection ports.

## Branch lifecycle

The [development branch](https://github.com/Neguchads/caos-gba-recomp/tree/development) is the integration target for source changes. Master is reserved for the public landing page until release gates are closed. See [active pull requests](https://github.com/Neguchads/caos-gba-recomp/pulls) and [governance](https://github.com/Neguchads/caos-gba-recomp/blob/development/GOVERNANCE.md).

## Community contributions

Testing, code reviews, documentation, accessible UI, translations, research and local mod support are welcome. Use [pull requests](https://github.com/Neguchads/caos-gba-recomp/pulls); issues are currently disabled on this fork. Review [governance](https://github.com/Neguchads/caos-gba-recomp/blob/development/GOVERNANCE.md) and use development for code integration.

## Credits and legal

[GBARecomp](https://github.com/sergiomanzur/gbarecomp) (PolyForm Noncommercial 1.0.0) · [recomp-ui](https://github.com/RetroPortingToolKit/recomp-ui) (MIT at the pinned revision) · [cvaos](https://github.com/testyourmine/cvaos) (MIT) · [Dawn of Sorrow Recomp](https://github.com/Neguchads/cdos-nintendods-recomp) (presentation reference).

The game belongs to its rights holders. This is an independent fan project. Use only your own legal game dump. Historical upstream assets and root project rights still require review; no redistribution permission or commercial use is implied. The banner is original geometric artwork, not a game screenshot.

## Consolidation status

PRs #11–#13 consolidated checkpoint safeguards, the orphan audio branch and branch governance after nine successful jobs each. The development evidence catalog tracks 25 requirements across nine subsystems. Source and synthetic CI are not real-ROM gameplay or release certification. See [branch strategy](https://github.com/Neguchads/caos-gba-recomp/blob/development/docs/BRANCH_STRATEGY.md), [roadmap](https://github.com/Neguchads/caos-gba-recomp/blob/development/ROADMAP.md) and [handoff](https://github.com/Neguchads/caos-gba-recomp/blob/development/HANDOFF.md). This publication changes documentation only; the historical runtime is not promoted.

## Development workflow

The development branch tracks the engineering workflow, acceptance evidence, roadmap, and handoff. Proposed runtime work goes through a scoped pull request into development. This branch publishes the project overview.

[Development branch](https://github.com/Neguchads/caos-gba-recomp/tree/development)
