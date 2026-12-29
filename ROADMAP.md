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

- External AriaRecomp review refreshed against GitHub on 2026-12-19: `v0.9.3` (`ae0ec3e`) remains latest; root license is unreported. Reuse regression scenarios and packaging practices only; do not copy code/assets without explicit rights. See local evidence in `logs/verification/2026-12-19-aria-external-review/analysis.md`. Definitive public release gate remains authoritative.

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

PR #17 remains the single PR for F1 and local saves. At `2ab0e4d`, the Windows MinGW Release build, focused tests (5/5), full CTest (44/44), branch policy (4/4), repository audit and all nine GitHub CI jobs pass. The CDOS-style single-panel Home, focus pause hook, live translations and per-row slot availability have independent source review. Real-window visual capture failed because the Windows UI helper could not activate the app window; rendered fidelity, physical-input and gameplay checks stay deferred until all six slices are implemented. PR #17 remains open/draft. See the [F1 port spec](docs/superpowers/specs/2026-12-09-cdos-f1-menu-port.md), [visual contract](docs/UI_DESIGN_SYSTEM.md#cdos-f1-visual-parity-target), and [handoff](HANDOFF.md).

At the end of all six slices, collect owner checks for the real-window appearance, physical controls, persisted locale, focus pause/mute, state slots, F12, SRAM round-trip/backups, EWRAM editing and quick cheat profiles. The scenario runner's frame-count issue and generated-BIOS handling remain in slice 6.

Execution order confirmed on 2026-12-05: 1, 3, 2, 5, 4, 6. Complete implementation and available verification before moving between slices. Collect owner-run checks at the end and keep one PR per slice.

Slice 3 already has draft PR #23 (`feature/cdos-controls`) and a dedicated worktree. Audit its current branch and evidence after slice 1; preserve the existing work and avoid creating a duplicate PR.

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
## Release e launcher checkpoint — 2026-12-19

A candidata `release-0.1.0-rc.3` foi adicionada somente à biblioteca local do RecompLauncher. A ROM USA confere com o SHA-1 do projeto. O fluxo **Play** não foi iniciado; a tela do app ainda informa quatro itens para revisão e nenhum save. Não houve listing público, upload nem pacote publicado. O gate legal de distribuição continua bloqueado.

PR #17 segue draft com a fatia F1 e a candidata local; a atualização do README público foi integrada em `master` pelo PR #26, commit `1a6410031e3398c5f57a2c35c08d9e86aa48622c`. A implementação F1 e o registro do launcher local estão no commit `9bbb18f`; a branch permanece sincronizada; áudio, mods e launcher preservam work in progress local não commitado. Seguir a ordem das fatias em `docs/BRANCH_STRATEGY.md`.

## SRAM review follow-up

- Corrected the reversed SRAM IWRAM copies and Thumb seeds in `game.toml`. The local 600-frame boot confirmed the copied bytes and pointers. Windows Release build, 13 selected CTest checks and the private rc.4 package startup passed.
- Pending: in-game statue save, cold restart and slot reload. The local launcher entry still points to rc.3. See `docs/ECOSYSTEM_RESEARCH.md` for external project comparisons and `release/0.1.0-rc.4/NOTES.md` for the candidate identity.

## Sync and release checkpoint — 2026-12-19

- Public homepage update PR #26 is merged to `master`; no game release is published on GitHub (`gh release list` returned none). Local `release/` has rc.2–rc.4 notes; rc.4 is a private test candidate, not a public package.
- `development` is synchronized at `4251ad2`; F1 PR #17 is open draft/CLEAN with 9/9 GitHub checks at `ba9bbc1`. A disposable rc.4 launch reached the ROM picker without the SDL2 missing-DLL error, but window automation could not activate it; no F1 screenshot or visual comparison was captured. Physical/gameplay tests are reserved for the final owner pass. See local record `logs/verification/2026-12-19-f1-visual-smoke/verification.md`.
- Controls PR #23 and graphics PR #25 remain drafts/DIRTY against the advanced development base. Preserve the required slice order; do not merge or rebase them before F1 acceptance and current diff/check review.
- Implementation order in `docs/CDOS_PARITY.md` is 1,3,2,5,4,6; integration order in `docs/BRANCHES.md` is #17, #25, #23 after owner acceptance. Reconcile with the owner's latest instruction before changing a branch base.
- Local audio/mods/launcher worktrees contain uncommitted changes. Preserve them and inspect before any sync or cleanup. The branch/worktree inventory is recorded in `HANDOFF.md`.
- Legal gate remains Blocked; no public executable release until legal, distribution and remaining runtime gates are closed. `docs/RECOMPLAUNCHER.md` now identifies local rc.4 as the private candidate and records that the installed app still points to rc.3. Do not publish to RecompLauncher per owner instruction.
- Usage reached 88% of the 300-minute window; the owner then requested saving progress and finishing later. The disposable copy is configured with the USA ROM and a separate save directory, but relaunch still opens the ROM picker. The owner stopped Computer Use with Escape; a follow-up process inventory found no running `aria_recomp.exe`. No ROM boot or F1 capture occurred. The goal is paused; resume steps are in `HANDOFF.md` and the ignored verification record.

## Branch and documentation checkpoint — 2026-12-19

- Owner resumed sync/configuration work and explicitly said not to open the game in this stage.
- Live local/remote baselines match: `master` `1a64100`, `development` `4251ad2`, F1 `ba9bbc1`, controls `239ce3c`, SDL_GPU `fcaf45a`. PR #17 is draft/CLEAN with nine green checks at its current head; #23 and #25 are draft/DIRTY because they target the older `1cf96c3` base. Keep the prescribed slice order; no rebase or merge was performed.
- PR #26 already completed the public homepage update. The README on `master` matches `origin/master` and points the Roadmap link to `development/ROADMAP.md`.
- Local-only audio, mods, and launcher worktrees remain intact. Cleared only their misleading `origin/development` tracking metadata; no WIP was committed or pushed. Five remote refs remain above the policy budget; ref deletion is owner-controlled.
- The documentation update was pushed to the existing F1 PR as `13d67ca`; its nine refreshed GitHub checks were queued/in progress immediately after push. Check live CI before considering integration. See HANDOFF for exact scope.
- No game window was opened, no GitHub release was created, and RecompLauncher was not touched. Legal clearance and runtime/device release gates still block public distribution.

## PR synchronization checkpoint — 2026-12-19

- PR #17's synchronized head `7ee4db9` passed all nine GitHub checks and remains CLEAN/draft. Its description now separates current CI from older local full-CTest evidence and lists visual/owner checks as pending.
- PR #23 and #25 descriptions now identify their source base (`1cf96c3`), current target (`4251ad2`), matching local/remote topic heads and DIRTY integration state. No rebase was performed.
- No public release exists. Current docs-only update will move the F1 PR head; verify the refreshed CI before integration. The game remains unopened in this stage.

## Branch governance adoption

- [x] Prepare repository-specific policy and recovery inventory.
- [ ] Review CI, current rulesets and owner-approved cleanup; preserve runtime slice sequence.


- [x] Vendor the read-only CHAD governance validator and seven contract tests.
- [ ] Verify exact new-head CI and independent review.

## Branch consolidation priority — 2026-12-14

- [x] Audit all current refs and record five exact squash tree matches in docs/BRANCHES.md.
- [ ] Complete PR #24 review and CI; owner backs up and cleans merged refs.
- [ ] Complete existing runtime acceptance and sequentially merge #17, #25, #23, rerunning CI on each current base; no new slices while above four total refs.

## Integration checkpoint

Governance PR #24 merged at `4251ad2`. F1 includes the updated development base. After explicitly building the excluded test targets, Windows CTest passed 44/44, focused Python checks passed and the repository audit found no violations. PR #17 remains draft pending owner checks.

## Integration checkpoint — 2026-12-21

- PR #17 merged into `development` at `e456f6f` after exact-head GitHub CI (9/9), a full local Release build, CTest and Python checks. No game window was launched.
- PR #25 has been synchronized locally with `origin/development` at `e456f6f`. Merge conflicts were resolved by retaining the F1/save coverage and SDL_GPU work together. The local build compiled `aria_recomp.exe` with DXIL/SPIR-V shaders. The project build script's CTest selection passed 13/13; the focused integration selection passed 8/8, including native menu, save interop, settings rows, GPU settings, viewport, sync policy, shader bytes and graphics.
- The independent review of the staged merge found no P0–P2 issues. A hidden D3D12 runtime smoke did not return within 60 seconds and was stopped; Vulkan runtime smoke was not attempted. Backend startup/presentation remains unverified in this session. Visible visual and 1080p/4K performance checks remain for the owner's final test.
- Next: commit and push the normal merge update to `feature/cdos-sdlgpu`, check CI for the exact new head, then merge PR #25 with a head-SHA match. After that synchronize PR #23 with the current development, review the exact diff and rerun the checks before merging.

## Usage stop checkpoint — 2026-12-21 (controls integration)

Primary Codex usage reached 84% of the 300-minute window. Stop implementation at this point. The controls integration is prepared locally but not committed or pushed. Worktree `C:\Users\Desktop\.codex\worktrees\aria-controls\caos-gba-recomp` is on `feature/cdos-controls` at `239ce3c`; `origin/development` is `e1379a4` (PR #25 merged after the prior checkpoint). The development merge is resolved and staged, with the compact mouse-capture fix currently unstaged in `cmake/AriaRuntimeMenu.cmake` and `tests/test_native_menu.cpp`. Preserve `.local-build-host/`, `.serena/` and untracked `audit-gemini.md`.

The capture bug was caused by selected-row auto-scroll moving the Controls content out of the child viewport while a mouse binding was being captured. The renderer now suppresses that reveal while capture is active and hides the redundant glyph table during capture. NativeMenuTest asserts the capture target has positive area, is within the 480x320 viewport, and resets after cancellation. Build linked `aria_recomp.exe`; focused integration CTest passed 9/9; all project CTest executables built locally passed 22/22; Python unittest discovery passed 38/38. A broad CTest invocation also listed 27 upstream `gbarecomp` tests as Not Run because those third-party executables were not built in this configuration. `pytest` is unavailable in the environment. Independent review found no P0-P2 findings. No game window was opened and no physical controls/backend GPU test was done.

GitHub PR #23 remains open/draft with old checks from its pre-integration head; do not treat those checks as validation of this merged state. First resume: check usage, then run `git status --short --branch; git diff --check; git diff --cached --check` in the controls worktree. Review the staged and unstaged resolution, stage only the intended tracked merge, commit normally, push without force, wait for exact-head CI and verify it. Update PR #23 evidence, mark ready, then merge with an exact head-SHA guard. After merging, fast-forward local development and prune only the safely integrated topic ref.

Next slices remain audio, mods and launcher; their dirty worktrees are preserved and have not been integrated. The requested final state of exactly `main`, `development`, `tests` is not reached: GitHub still uses `master` as default and branch rules, and local/remote refs need a deliberate migration only after all slices are safely integrated. Preserve all three WIP worktrees. Leave real-window/device and 1080p/4K measurements for the owner's final test, and do not open RecompLauncher or publish a release.
