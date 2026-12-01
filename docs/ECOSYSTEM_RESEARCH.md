# Recompilation ecosystem research and adoption plan

Reviewed 2026-12-01. Source references below are exact observed revisions; stars are a snapshot, not a quality or licensing score. This is a sample of relevant public projects, not an exhaustive ranking. Concepts are adapted to the pinned ARMv4T/GBA runtime; no external project code or game assets are imported.

| Reference | Observed resource | CAOS decision |
|---|---|---|
| [CDOS](https://github.com/Neguchads/cdos-nintendods-recomp/tree/0162a160caaca1f5082f5b5409c056822339df35) | docs/BUILD_CACHE.md, tools/mod_resolver.py, recomplauncher.json | Private hash-verified incremental AOT implemented; mod profiles and launcher paths later |
| [CCOD](https://github.com/Neguchads/ccod-xbox-recomp/tree/fb64114c3b5a6a23ab534ef6f264e9be281de10e) | tools/test_menu_search.cpp, docs/AUDIO-AUDIT.md | F1 cross-section search implemented; audio diagnostics planned |
| [CSOTN](https://github.com/Neguchads/csotn-saturn-recomp/tree/c0a656d66f3663d2f646cdcca65ec3d66e16149a) | docs/MODMENU.md, scripts/prepare_player_build.py | Disposable test saves and session-only cheats as next integration; GPL-3.0 code not copied |
| [CHAD Recomp](https://github.com/Neguchads/chad-recomp/tree/7a9968ff853340c2c3e751c387baf2fbcb913766) | docs/FEATURE_ASSURANCE.md | Keep canonical evidence registry, avoid guessed completion percentages |
| [SymphonyRecomp](https://github.com/BlackLabelHQ/SymphonyRecomp/tree/5b2044a2cee9c26f85f896b183ccc1a7c10e156a) (1,191 stars) | README, build/release workflows | Separate player and developer paths, honest beta status; no code reuse, no AI PRs to that project |
| [NocturneRecomp](https://github.com/birabittoh/NocturneRecomp/tree/9e13e959fbfd88f0a91ca3c804b0eccbee8bdaa9) (448 stars, MIT) | docs/making-mods.md | Asset-first mod catalog, ordered overrides, isolated trusted native plugins; not Xbox code |
| [MinishCapRecomp](https://github.com/mstan/MinishCapRecomp/tree/47e8dd5a1998661fbd7b4e13efeae01ffb07278d) | tools/savestate_roundtrip.py | Byte-identical serialized roundtrip and deterministic replay checks implemented |
| [Aria alternate recomp](https://github.com/Zaxaerith/CastlevaniaAriaOfSorrowRecomp/tree/b269ce9fbe7d54ddc20129f6a872978d72eb2de3) | README, rebuild/verify scripts | Exact A2CE ROM identity and SRAM fixture contract cross-check; framework provenance blocker noted |
| [Metroid Prime recomp](https://github.com/ethannicholas/prime-recomp/tree/aee55ab6d2e73bfd800ac60756c94d422acc74eb) (MIT) | docs/dev/audio.md | Record actual audio-path evidence; do not transplant GameCube DSP |
| [GBARecomp](https://github.com/mstan/gbarecomp) | current engine ecosystem, room-aware display, mod APIs | Inspect pinned APIs before enabling; current project pin remains unchanged |

## Adoption priorities

1. Implement and test incremental local builds, menu search and strict state/replay checks in this slice. No ROM, game code or third-party assets in shared caches/CI.
2. Data-only asset packs: explicit local manifest, hash/path validation, original-mode fallback, stable priority order; only after room-specific graphics parity and authorization. No automatic native DLL execution.
3. Save profiles and disposable playtest mode: isolate battery saves, states and settings, import user files only after validation; no fabricated checkpoints. Preserve stock gameplay and make cheats opt-in.
4. Reuse pinned GBARecomp audio replacement and mod APIs if validated; measure underruns, timing and audio output before adding replacement formats. Do not claim native surround or high-resolution audio based on another console.
5. RecompLauncher: local generation first, validated SDK manifest, data paths and clean packaging. No release download badge until distribution rights and actual gameplay gates are closed.
6. Platform portability and accessibility: Steam Deck device tests, keyboard/controller focus, remapping and bilingual text; no Android claim from desktop CI.

License boundary: GBARecomp is PolyForm Noncommercial at the current pin; root project rights are not cleared. MIT references do not change those constraints. No code is copied from GPL or unlicensed repositories. Synthetic build and mock tests do not certify the original campaign.

## Second adoption slice

PR #9 implements the initial CSOTN/CDOS/Nocturne-inspired profile and data-only background path: validated single HDBG asset, namespace keyed by content hash, private save copy, no plugin loading, and safe save-state path/transaction adapters. Full asset layering, music, native mod management and real gameplay acceptance remain open.

## Third adoption slice

CCOD/Prime-inspired audio evidence now consumes the pinned engine's existing direct/bridge transport probe rather than replacing its APU/SDL audio stack. Tests cover parser failure paths and pinned audio mixer/clock regression targets. HD background pack scope is restricted to actual pillarbox margins. Real device and ROM audio evidence remains mandatory; music replacement requires verified song lifecycle and save-state synchronization.
