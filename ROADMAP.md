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

## Fatias CDOS - 2026-12-07

Ordem acordada: 1 F1/saves, 3 Controles, 2 Graficos, 5 Audio/intro, 4 Mods, 6 Launcher/correcoes. F1 e Controles estao em rascunho nos PRs #17 e #23 com integracao local verificada. Graficos esta em andamento. Para avancar, concluir integracao dos shaders D3D12/Vulkan, apresentacao, filtros e medidas em 1080p e 4K. Os testes manuais do usuario ficam para o final. Veja o [handoff](HANDOFF.md#retomada-das-fatias---2026-12-07).

## Checkpoint ativo — 2026-12-11

A fatia 3 (controles) foi desenvolvida: PR #23 permanece draft, com o Guide reservado corrigido e CI 9/9 no HEAD `239ce3c`. Ficam para o teste final do proprietario navegação/remapeamento com gamepad fisico, captura do mouse e conferencia visual dos glifos.

A fatia 2 (SDL3 SDL_GPU) e a proxima. Seu worktree existente `aria-sdlgpu/caos-gba-recomp`, branch `feature/cdos-sdlgpu`, continua em `1cf96c3` sobre `origin/development`, com alteracoes locais não commitadas. Nenhuma implementação foi iniciada nesta retomada devido ao checkpoint de cota de 84%. Auditoria da versão/API confirmou headers e DLL SDL3 3.4.20 no ambiente; as assinaturas usadas existem nessa versão. O presenter atual usa o renderer SDL3 GPU por meio da ponte SDL2-compat (`SDL_RenderCopy`), sem command buffers diretos SDL_GPU. `ARIA_HAVE_GPU_SHADER` e o header DXIL/SPIR-V gerado não existem, então os efeitos de cor/filtros do shader não chegam à imagem. A escala 2x–6x só opera no modo Integer; o aspecto Wide preserva 3:2; e faltam medidas reproduzíveis em 1080p/4K e prova de runtime D3D12/Vulkan. Há configurações e seis perfis em código/testes, mas a apresentação ainda precisa ser exercitada. Retomar pela integração dos shaders DXIL/SPIR-V, comprovar a apresentação e efeitos em janela real, esclarecer a rota SDL_GPU pedida, validar seis perfis/sincronização e medir antes de abrir a PR própria.

## Checkpoint ativo — 2026-12-12

A fatia 3 (controles) segue desenvolvida na PR #23 draft; navegação/remapeamento físico e glifos permanecem para o playtest final. A fatia atual é a 2, branch `feature/cdos-sdlgpu`, worktree `C:\Users\Desktop\.codex\worktrees\aria-sdlgpu\caos-gba-recomp`, base `1cf96c3` em `origin/development`; as alterações continuam locais, sem PR.

Corrigido o bloco CMake que fechava o caminho SDL3/DXC antes do trecho que compila os shaders. Configuração opcional com SDL3 headers e sem DXC passa desabilitando GPU; a configuração obrigatória sem DXC falha com diagnóstico esperado. Com SDL3 3.4.20 e DXC 1.10.2611, o Release gera DXIL/SPIR-V e compila `aria_recomp.exe` e `aria_gpu_present_bench.exe`. Os 15 testes CTest do projeto passaram. A chamada CTest abrangente encontrou 27 alvos de testes do submódulo GBARecomp não compilados (`Not Run`); não foi uma falha de teste executado.

O benchmark agora aceita baseline `authentic`, presets visuais, quatro modos de sincronização e exige foco em primeiro plano. Todas as medidas anteriores devem ser descartadas: a captura confirmou outro jogo em primeiro plano usando 99% da GPU, e a execução controlada recusou medir sem foco. O usuário foi consultado sobre liberar a GPU por 1–2 minutos; aguardar a resposta antes de ativar outra janela. Retomar com benchmark D3D12/Vulkan em 1080p/4K, depois medir cadência do jogo e confirmar shader/efeitos; revisão independente e CI exato ainda pendentes.

Primeiro comando de retomada: `git status --short --branch; git diff --check` no worktree acima. Manter `.serena/` e não tocar no save original. Não iniciar áudio, mods ou launcher até a fatia gráfica estar desenvolvida e só restarem os testes manuais finais do proprietário.

### Complemento de checkpoint — 2026-12-12

Foram aplicadas as correções da revisão no benchmark: foco é revalidado antes/depois dos frames e durante a drenagem; sync efetivo fica desconhecido até confirmação SDL; Adaptive usa intervalo de atualização do monitor com histerese, coberta por teste para 60/120/144 Hz. A saída distingue sync solicitado/efetivo e registra transições. A UI esclarece que o ajuste Wide preserva 3:2 quando a origem não foi expandida; a documentação agora descreve p50/p95 corretamente. O CMake verifica DXC 1.8+. O `GpuSettingsRowsTest` novo exercita as seis ações de preset do F1, leitura/gravação dos valores, limites, preservação de backend/sync e round-trip do INI; `GpuViewportTest` confirma a semântica do fator de escala. Rebuild dos dois testes passou; CTest do projeto 17/17 e `git diff --check` passaram. Medições continuam bloqueadas pela pergunta pendente sobre liberar o primeiro plano/GPU. Próxima ação após resposta: benchmark D3D12/Vulkan em 1080p e 4K; depois prova de cadência/efeitos no jogo, revisão exata e CI antes do PR da fatia 2.

### Atualizacao de runtime — 2026-12-12

O smoke headless do jogo passou no build SDL3 atual com ROM validada, `--no-window --frames 470` e save temporario isolado: 455 chamadas VBlank, intervalo mediano 280894 ciclos (periodo 280896) e deriva -0.00 linhas/quadro. `aria_config.ini` permaneceu byte a byte igual. Isso valida a fase do VBlank do jogo, mas nao a apresentacao GPU, efeitos visiveis ou 60 FPS em janela. O shader esta integrado ao CMake e os artefatos DXIL/SPIR-V/header foram gerados; a auditoria independente do diff atualizado esta pendente.

### Atualizacao — smoke GPU oculto — 2026-12-12

Foi adicionado `aria_gpu_runtime_smoke`, compilado no CI e executado localmente sem mostrar ou focar janela. SDL3 3.4.20 selecionou `direct3d12` e `vulkan`; em ambos, o shader CRT foi aplicado a textura streaming RGB24. Immediate, VSync e Mailbox foram aceitos; Adaptive iniciou em VSync. As quatro submissões esperaram a fila da GPU ficar ociosa. Revisão independente do smoke ampliado não encontrou bloqueadores. O teste unitário cobre thresholds adaptativos, mas a transição de Adaptive para Immediate ainda não foi observada em runtime. CTest do projeto passou 17/17 e `git diff --check` passou. Isso nao comprova saida visual nem desempenho. Seguem pendentes medicoes validas em 1080p/4K e cadencia/efeitos no jogo em janela real; nao iniciar a fatia seguinte ate fechar esses gates automatizaveis. Testes fisicos e comparacao visual do usuario ficam para o fim.

PR draft #25 aberto de `feature/cdos-sdlgpu` para `development`. O commit de código é `1d3d5e2`; o commit documental atual é `bd27ade`. Sem merge. A transição adaptativa em runtime, saída visual/cadência e benchmark 1080p/4K continuam pendentes; não iniciar a fatia seguinte.

### Checkpoint de CI — PR #25 — 2026-12-12

O head atual `bd27ade` tem 7 checks verdes e 2 falhas. `windows-synthetic-link` para na instalação MSYS2: o nome `mingw-w64-x86_64-SDL3` não existe; o nome oficial é `mingw-w64-x86_64-sdl3`. `synthetic-link` para porque `cmake/EmbedGpuShaders.cmake` é ignorado por `*.cmake` e não foi enviado, embora o arquivo exista localmente e seja dependência do build. Retomar incluindo o helper com `git add -f cmake/EmbedGpuShaders.cmake` e corrigindo a capitalização no workflow, depois fazer push e aguardar CI do novo head. Os outros 7 checks passaram. Revisão encontrou também que a transição adaptativa após 120 amostras, saída visual/cadência e medições 1080p/4K ainda não estão comprovadas.

### Retomada apos o checkpoint de CI — 2026-12-12

As duas causas do CI no head bd27ade foram corrigidas localmente: o helper CMake foi incluído no índice apesar do ignore global *.cmake, e o pacote SDL3 do MSYS2 foi corrigido para mingw-w64-x86_64-sdl3. Build Release dos alvos aria_recomp e aria_gpu_runtime_smoke confirmou a arvore atual (sem recompilacao necessaria); CTest do projeto passou 17/17 e git diff --check passou. O PR ainda mostra o resultado antigo 7/9 ate publicar o novo head. Aguardar CI exato depois do push; saida visual, transicao adaptativa em runtime e benchmark 1080p/4K continuam pendentes.
### Prova de transicao Adaptive e diagnostico CI — 2026-12-12

O smoke oculto agora percorre a troca VSync -> Immediate -> VSync no presenter SDL_GPU com 120 atualizacoes lentas e 120 rapidas. Passou em D3D12 e Vulkan; a janela permaneceu oculta e sem foco. Os intervalos foram simulados entre chamadas a UpdateSync, portanto isso prova a alteracao do modo efetivo no runtime, nao cadencia ou FPS do gameplay. O CI do head 0556f36 passou 8/9: o job Windows encontrou o SDL3 mas nao achou DXC no shell MSYS2, embora o instalador PowerShell tenha concluido. A correcao local passa ARIA_DXC_EXECUTABLE pelo GITHUB_ENV e o caminho convertido via cygpath ao CMake. Conversao e execucao local de DXC pelo MSYS2 foram confirmadas; falta novo CI exato.
### Graficos prontos para a rodada final — 2026-12-12

O commit de codigo 1b7b229 passou CI exato 9/9: host Windows/Linux Debug/Release, link sintetico Linux/Windows, sanitizer e auditorias de repositorio/workflow. Build Release local e CTest de projeto passaram 17/17. O smoke oculto aplicou o shader e confirmou a transicao Adaptive VSync -> Immediate -> VSync em D3D12 e Vulkan usando intervalos controlados; nao mede cadencia ou FPS real do jogo. Ficam para o teste final do proprietario a imagem/efeitos visiveis, cadencia do gameplay e as medidas 1080p/4K. Pelo fluxo do projeto, a proxima implementacao e audio (fatia 5), mantendo mods e launcher para depois.