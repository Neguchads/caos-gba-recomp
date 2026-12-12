# CAOS definitive edition handoff — 2026-12-01

Baseline: `f00abd91ee8338b4378e279e1aa4a5a3a8ab8525` (master). Integration: development; topic: hardening/definitive-foundation.
No prior Actions runs or open PRs/issues were returned at intake.

## PR workflow handoff � 2026-12-03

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

## Retomada das fatias - 2026-12-07

- F1 e saves no PR #17 e controles no PR #23, ambos em rascunho com 9/9 verificacoes. A integracao local em integration/f1-controls no commit b55b1d9 corrige captura de teclas em janela estreita. Passaram 15 CTest, 26 testes Python, 30 frames em janela e 600 sem janela com perfil isolado. Os testes manuais do usuario ficam para o final.
- Graficos e a fatia atual no worktree aria-sdlgpu/caos-gba-recomp, branch feature/cdos-sdlgpu sobre 1cf96c3. Mudancas locais incluem configuracao, cards do F1, geometria, selecao SDL3 SDL_GPU via SDL2-compat e shader HLSL. Ainda sem build integrado e sem PR. Passaram 12 CTest host-only de configuracao e o smoke dos callbacks com e sem a integracao SDL3. A prova separada apresentou 120 frames em D3D12 e 120 em Vulkan na RTX 3060. O shader compilou em DXIL. O DXC do Windows SDK nao gera SPIR-V.
- Primeiro comando no worktree de graficos: git status --short --branch. Depois, obter DXC com SPIR-V, integrar a geracao DXIL/SPIR-V no CMake, compilar com AOT privado e validar a apresentacao e os efeitos no executavel da branch. Ajustar escala inicial, validar os escaladores avancados (MMPX, OmniScale e ScaleFX-Hybrid ainda sao aproximacoes de passe unico) e medir em 1080p e 4K. Abrir PR proprio para development. Audio, mods e launcher aguardam essa fatia, nessa ordem.
- Pausa de implementacao conforme a diretriz de cota. A janela Codex de 300 minutos marcou 86%.

## Handoff de cota — 2026-12-11, 84%

- Meta retomada pelo usuário: concluir as seis fatias na ordem 1, 3, 2, 5, 4, 6. F1 está em PR #17 draft; controles estão desenvolvidos na PR #23 draft. Correção Guide no commit `8d1659f`; HEAD atual da PR `239ce3c` passou CI 9/9. Os testes físicos/visuais do proprietário permanecem para o final.
- Próxima fatia: 2, gráficos SDL3 SDL_GPU. Worktree `C:\Users\Desktop\.codex\worktrees\aria-sdlgpu\caos-gba-recomp`, branch `feature/cdos-sdlgpu`, HEAD `1cf96c3` sobre `origin/development`. Alterações anteriores rastreadas e arquivos novos de presenter/configuração/shaders permanecem locais e não commitados; preservá-los, assim como `.serena/`.
- Auditoria técnica somente leitura desta retomada: configuração persistente, UI, perfis e um presenter protótipo estão presentes; os testes localizados cobrem valores/persistência, não a imagem renderizada nem desempenho. Bloqueadores: `ARIA_HAVE_GPU_SHADER` não é definido, deixando o shader e ajustes de cor/filtros fora do caminho renderizado; escalador 2x–6x só afeta Integer; “Wide” mantém o aspecto 3:2; sem medidas reproduzíveis de frame time em 1080p/4K; sem prova de inicialização/renderização da bridge em D3D12 e Vulkan. Auditoria da API SDL3 pinada ainda pendente.
- Evidência anterior deste handoff diz que testes host-only, smoke da bridge, 120 frames em cada backend e DXIL passaram. Trate os frames D3D12/Vulkan como alegação histórica ainda não reproduzida nesta auditoria: localize o artefato/roteiro e repita antes de considerar prova de runtime.
- Cota Codex observada: 84% da janela de 300 min; implementação interrompida por essa regra. Primeiro comando ao retomar: `git status --short --branch; git diff --check` neste worktree. Em seguida leia este checkpoint, conclua a auditoria da versão/API SDL3 com documentação oficial, faça um plano de menor mudança, e só então implemente/cubra shaders, backend, escala, perfis e métricas. Não tocar nas outras fatias até completar a 2; abrir uma PR própria após a implementação e CI.
### Addendum — SDL3 API audit

The read-only API audit completed before the quota stop. Local SDL3 headers, config version and DLL are 3.4.20; the used GPU renderer/state/swapchain API signatures and present modes exist in that version. The project asks for SDL3 >=3.4 and does not vendor or pin SDL3. The current bridge creates the SDL3 GPU renderer but submits via SDL2-compat `SDL_RenderCopy`; direct command-buffer SDL_GPU usage has not been shown. No actual D3D12/Vulkan runtime was validated in this audit. The concrete shader blocker is that neither `ARIA_HAVE_GPU_SHADER` nor generated shader-byte header/compile steps exist.

Official references checked: `https://wiki.libsdl.org/SDL3/SDL_CreateGPURenderer`, `https://wiki.libsdl.org/SDL3/SDL_CreateGPUShader`, `https://wiki.libsdl.org/SDL3/SDL_SetGPUSwapchainParameters`. All agent audits were read-only and made no code edits.
## Handoff � 2026-12-12, graphics slice

- Objective remains the full six-slice CDOS parity goal, ending with a playable local package through RecompLauncher. Order remains 1, 3, 2, 5, 4, 6. Controls are developed in draft PR #23; physical gamepad, mouse capture and glyph checks stay for the final owner playtest.
- Current worktree: `C:\Users\Desktop\.codex\worktrees\aria-sdlgpu\caos-gba-recomp`, branch `feature/cdos-sdlgpu`, HEAD `1cf96c3d7257d2e13f6bb7c10edfc69db13827e4` based on `origin/development`. All slice changes are uncommitted. Preserve `.serena/`; `compiler_probe.cpp` is a temporary diagnostic file created during this task and can be removed before staging. No PR exists for this slice.
- Fixed CMake conditional nesting around the optional SDL3/DXC path. With SDL3 headers present and DXC unavailable, optional configure succeeds and disables GPU shaders; with GPU required, configure fails with the expected DXC diagnostic. Restored DXC 1.10.2611 + SDL3 3.4.20 and built `aria_recomp.exe` and `aria_gpu_present_bench.exe`; generated `aria_video.dxil`, `aria_video.spv` and `aria_gpu_shader_bytes.hpp`.
- Verification: project CTest selection passed 15/15; `git diff --check` passed; local branch policy script states it only applies to pull requests. A full CTest attempt found 27 GBARecomp submodule executables absent (`Not Run`), while project tests passed. Do not report all 44 as passing.
- Benchmark tool now accepts `authentic|crt|crisp|vibrant|stress` and `vsync|immediate|mailbox|adaptive`, and requires foreground input focus. Discard all earlier numbers: desktop capture showed another game in foreground with RTX 3060 at 99% GPU, and a new run correctly refused background timing. Asked the user whether the game may be minimized/closed for 1�2 minutes; await that response before activating another window.
- Next: with a clean foreground, repeat D3D12 and Vulkan measurements at 1080p and 4K using Authentic and CRT, then verify actual game cadence and shader/effect output in the current build. Get read-only independent review of current diff; fix findings, rerun checks, update verification record, then open this slice's draft PR to `development`. Do not start audio/mods/launcher before graphics is developed and only owner tests remain.
- First command: `git status --short --branch; git diff --check`. Build directory: `G:\Recomps e Mods\Nintendo\GBA\builds\caos-sdlgpu-integration-f0baaba993bb4a718686ad89ef5a51d7`. Current usage checkpoint was 50% of the 300-minute window.

## Handoff update - 2026-12-12 (post-review fixes)

- Rebuilt `aria_recomp.exe` and `aria_gpu_present_bench.exe` successfully with the session PATH including `C:\msys64\mingw64\bin`; the prior silent compiler failure was a missing compiler-DLL search path, not a source error.
- Current project CTest set 1-15 passed 15/15. `git diff --check` passed. CMake validates DXC 1.8+; benchmark checks foreground focus around every submitted frame and GPU drain, and reports requested/effective sync plus adaptive transitions.
- UI text clarifies that Wide only fills 16:9 when the game source is expanded; docs describe measured p50/p95 correctly. Independent review found no remaining code blocker; performance proof is pending.
- Do not launch/focus the benchmark over the user's current game until they answer the pending request to free the foreground/GPU. Once available: measure D3D12 and Vulkan at 1080p/4K, then capture actual game cadence/effects before PR for slice 2.
- Adaptive VSync now samples the current SDL display refresh rate, applies 20%/8% hysteresis, and falls back to a 60 Hz interval when unavailable. The benchmark leaves effective sync unknown until SDL confirms a swapchain update.
- Verified the pinned MC-WS-002 cadence probe survives CMake adaptation beside SDL_GPU in generated aria_host_window.cpp. Enable GBARECOMP_PRESENT_CADENCE=1 and set GBARECOMP_PRESENT_CADENCE_DUMP before launch; analyze the CSV with third_party/gbarecomp/tools/analyze_present_cadence.py.
- Extracted Adaptive VSync thresholds into gpu_sync_policy.hpp and added GpuSyncPolicyTest (60/120/144 Hz plus invalid-rate fallback). Release rebuild of game/benchmark/test passed; current project CTest is 16/16. CI builds/runs the policy test on Linux and Windows.
- The independent read-only reviewer rechecked the refresh policy helper and Linux/Windows CI wiring and found no new blocker. The 16/16 project CTest run is after the latest presenter changes.

## Handoff update - 2026-12-12 (headless frame check)

- Slice 3 controls is already implemented on `feature/cdos-controls`; PR #23 is open as draft with all 9 CI checks green. Independent source audit found no functional gap. Keep physical controller navigation, mouse capture and glyph appearance for the final owner playtest.
- Current slice remains 2 on `feature/cdos-sdlgpu`, HEAD `1cf96c3d7257d2e13f6bb7c10edfc69db13827e4` plus local changes. Preserve `.serena/` and all existing untracked/build artifacts. Do not stage the local verification log.
- Re-ran the guest VBlank regression against the current Release game, with a ROM accepted by the local validator, `--no-window --frames 470`, an isolated temporary save and SDL DLL search path. Result: 455 waits, median 280894 cycles versus 280896 expected, -0.00 scanlines/frame. `aria_config.ini` stayed byte-for-byte unchanged. This proves guest VBlank phase only; it does not prove visible presentation, shader output, GPU runtime, or 60 FPS on screen.
- Current CMake source includes DXC 1.8+ validation, compiles HLSL to DXIL/SPIR-V, generates `aria_gpu_shader_bytes.hpp`, and defines `ARIA_HAVE_GPU_SHADER`; the earlier handoff statement saying these were absent is superseded. A read-only audit of the current diff is in progress.
- Still pending: focused D3D12/Vulkan frame-time numbers at 1080p/4K and current-window presentation/effect/cadence checks. Do not activate, minimize, or close the other foreground game; the prior permission question is unanswered. After a clean foreground is available, measure both backends/resolutions, review exact diff, run exact-head checks, then open the graphics slice PR.
- First command: `git status --short --branch; git diff --check` in this worktree. Build: `G:\Recomps e Mods\Nintendo\GBA\builds\caos-sdlgpu-integration-f0baaba993bb4a718686ad89ef5a51d7`.
## Handoff update - 2026-12-12 (F1 graphics settings coverage)

- Updated read-only review of the current graphics source confirms shader generation/activation code and the required SDL3/DXC CI path are present. Remaining runtime gaps: verify shader creation and visible effects on D3D12 and Vulkan; get valid 1080p/4K frame-time numbers; capture actual game presentation cadence. The scale factor is intentionally consumed in Integer mode, as the UI help text states; the viewport regression now checks that behavior.
- Added `test_gpu_settings_rows`, compiling production `settings_rows.cpp` with the GPU settings enabled. It checks all six F1 preset rows/actions, supported scale/safe-area ranges, callback reads/writes, backend/sync preservation and INI round-trip using a unique temporary config path. Added it to Linux and Windows synthetic-link CI.
- Build: `cmake -S <worktree> -B <build>`; `cmake --build <build> --config Release --target test_gpu_settings_rows test_gpu_viewport --parallel 4`. Focused tests passed 2/2; project CTest selection passed 17/17; `git diff --check` passed before this latest docs append. Guest VBlank smoke separately passed 455/470 with 280894-cycle median and no config mutation.
- Independent review of the new CMake/test/CI patch is pending. Keep the graphics changes on this one topic branch and do not stage `.serena/` or the local verification log.
- The foreground GPU benchmark is still unrun because permission to minimize/close the other game was not answered. Do not activate or hide it. Once a clean foreground is available, run D3D12/Vulkan at 1080p and 4K, confirm visible effects and presentation cadence, complete exact-head review/CI, then open the graphics slice PR. Owner visual parity and physical controls remain for the final playtest.
## Handoff update - 2026-12-12 (hidden GPU runtime smoke)

- Added `aria_gpu_runtime_smoke` and included it in the Linux/Windows runtime CI compile targets. It creates an SDL_WINDOW_HIDDEN window, confirms the hidden flag and lack of input focus after creation, renderer setup and frame submission, initializes the requested backend, applies the CRT shader, draws one synthetic frame and waits for SDL_WaitForGPUIdle.
- Built against the current Release tree and ran with SDL2-compat 2.32.74 plus SDL3 3.4.20. D3D12 and Vulkan both passed with `gpu_idle=true hidden_window=true`; neither run showed or focused a window. This validates startup and completed queue submission only; there is no visible pixel or gameplay cadence evidence.
- The 17 project CTests passed before this smoke utility was introduced. Rerun against the current tree before PR. `git diff --check` passed before the last smoke safety refinement; rerun it now. Independent review of the refined utility/CI wiring is pending.
- Still pending: valid focused 1080p/4K measurements and actual-game visible cadence/effect check. Do not activate the other foreground game. Do not start audio/mods/launcher until the graphics slice has no developer-owned gate left. User visual parity and physical controls remain for the final playtest.
- Resume with `git status --short --branch; git diff --check` in this worktree, then record final review and run the 17 project CTests. Benchmark only after a clean foreground is available.
## Handoff update - 2026-12-12 (post-smoke review)

- Independent reviewer rechecked the final runtime smoke, CMake and Linux/Windows CI wiring; no blocker remains. The smoke verifies hidden and unfocused state at creation, renderer setup and frame submission, then waits for `SDL_WaitForGPUIdle` before success.
- Final local evidence on the current uncommitted tree: Release target `aria_gpu_runtime_smoke` builds; D3D12 and Vulkan both pass with `gpu_idle=true hidden_window=true`; project CTest passes 17/17; `git diff --check` passes (only known CRLF normalization notices).
- No visible shader image or gameplay cadence was captured. Valid 1080p/4K timing and actual-game presentation/effects still require a clean foreground. Keep the other game untouched and do not start the next slice until these developer-owned graphics gates are resolved. Physical controller, mouse and owner visual checks remain for the end.
- Current source remains uncommitted on `feature/cdos-sdlgpu` at base `1cf96c3`; no PR yet. Preserve `.serena/`, do not stage `logs/verification`, and review the exact diff before the slice PR.
## Handoff update - 2026-12-12 (sync-mode smoke and review)

- Final hidden smoke build passed on the current Release tree. D3D12 and Vulkan both initialized, applied CRT to RGB24 streaming texture, submitted each requested sync mode and waited for GPU idle. Immediate, VSync and Mailbox were accepted; Adaptive initially resolved to VSync. Hidden/unfocused checks passed throughout.
- Current project CTest passed 17/17 and `git diff --check` passed. Independent review of the complete graphics diff and latest smoke extension found no P0-P2 blocker. Adaptive transition after its sampling window remains unverified at runtime; policy thresholds are unit-tested.
- Developer-owned gates remain: valid D3D12/Vulkan timing at 1080p and 4K, plus actual-game visible shader/cadence checks. Do not foreground or minimize the other game. Owner visual comparison and physical controller/mouse checks remain for the end.
- One draft PR for slice 2 is being prepared on `feature/cdos-sdlgpu` from `origin/development` at `1cf96c3`; no merge. Once opened, record its number and exact-head CI state here. Preserve `.serena/`; keep `logs/verification` unstaged.
## Handoff update - PR #25 opened

- Draft PR: https://github.com/Neguchads/caos-gba-recomp/pull/25, base `development`, head `feature/cdos-sdlgpu`, base SHA `1cf96c3d7257d2e13f6bb7c10edfc69db13827e4`, tested commit `1d3d5e24e47e43cce6352baec980750d8c624f7b`.
- Exact-head CI has 9 checks queued/in progress as of 2026-12-12 21:49 UTC. PR stays draft; no merge.
- Open gates: runtime Adaptive transition after its sampling window; visible shader/effect and actual-game cadence; valid foreground measurements on D3D12/Vulkan at 1080p/4K. User visual/controller playtest remains deferred until all slices finish.
- Next: refresh `git status --short --branch`, monitor PR #25 exact-head checks, then close only independent graphics gates that do not require foreground access. Do not begin audio/mods/launcher yet.
## Quota checkpoint - 2026-12-12 80 percent

- Stop point: Codex usage reached 80%; implementation paused as instructed. PR #25 remains draft, not merged. Code commit is `1d3d5e2`; documentation-only PR-head commit is `bd27ade`.
- Exact-head CI at `bd27ade`: 7 checks passed, 2 failed. `windows-synthetic-link` failed before configure because MSYS2 could not find package `mingw-w64-x86_64-SDL3`; official package spelling is lowercase `mingw-w64-x86_64-sdl3`. `synthetic-link` failed before compilation because `cmake/EmbedGpuShaders.cmake` is required by CMake but ignored by `.gitignore:8` (`*.cmake`). The helper exists locally, is not tracked, and must be force-added.
- The other seven checks passed: repository-policy, workflow-audit, sanitizer-host, host-tests Linux Debug/Release, host-tests Windows Debug/Release. No code error has been shown by either failed job; both stopped before compilation.
- Local last-known verification before these doc-only checkpoint edits: Release build of `aria_gpu_runtime_smoke`; D3D12 and Vulkan passed, with Immediate/VSync/Mailbox accepted and Adaptive resolving initially to VSync; project CTest 17/17; `git diff --check` passed. Independent review found no P0-P2 bug. Runtime Adaptive transition after sampling, visible shader output/cadence, and 1080p/4K measurements remain open.
- Working tree now has local ROADMAP.md and docs/CDOS_PARITY.md checkpoint updates plus ignored `.serena/`; `logs/verification` stays ignored. Preserve all. The missing shader embed file is also ignored and not staged.
- Resume first: `git status --short --branch; git diff --check; git check-ignore -v cmake/EmbedGpuShaders.cmake`. Then inspect the helper, `git add -f cmake/EmbedGpuShaders.cmake`, correct the MSYS2 package spelling in `.github/workflows/runtime-ci.yml`, update the verification docs, commit and push to PR #25, and check exact-head CI. Do not start audio/mods/launcher or foreground/minimize the other game.
## Graphics CI repair - 2026-12-12

- Controls slice is complete in PR #23; only owner physical controller and real-window mouse/glyph checks remain for the final playtest.
- On graphics PR #25, fixed the two pre-build CI failures locally: included cmake/EmbedGpuShaders.cmake despite the *.cmake ignore and corrected the MSYS2 SDL3 package to mingw-w64-x86_64-sdl3.
- Current Windows MinGW Release build targets aria_recomp and aria_gpu_runtime_smoke: passed (ninja: no work to do). Project CTest filter: 17/17 passed. git diff --check: passed.
- PR #25 exact-head checks still describe the old head bd27ade (7/9 passed); the new staged commit/push must trigger the CI rerun. No merge.
- Open graphics gates: Adaptive transition after its sampling window; visible output and game cadence; valid D3D12/Vulkan measurements at 1080p/4K. Do not focus, minimize, or close the other foreground game.
- Preserve untracked .serena/; do not stage ignored verification logs.
- First resume command: git status --short --branch; git diff --cached --check; git diff --cached --stat.
## Adaptive runtime smoke and Windows DXC CI - 2026-12-12

- Hidden runtime smoke now checks Adaptive VSync -> Immediate -> VSync through the SDL_GPU presenter. D3D12 and Vulkan both passed with 120 slow and 120 fast UpdateSync samples; window remained hidden and unfocused. This uses simulated intervals and does not prove game pacing or FPS.
- PR #25 head 0556f36 CI: 8/9 checks passed. Windows synthetic link now installs SDL3, but configure failed because DXC was absent from the later MSYS2 shell environment.
- Local workflow correction validates the extracted bin/x64/dxc.exe, exports ARIA_DXC_EXECUTABLE through GITHUB_ENV, and passes the cygpath-converted path to CMake. Local MSYS2 conversion and dxc --version succeeded.
- Workflow/smoke changes are local and require read-only review, commit/push, and exact-head CI. No merge.
- Game-visible output/cadence and valid clean-foreground D3D12/Vulkan 1080p/4K measurements remain unverified. Do not disturb the other foreground game.
- First resume command: git status --short --branch; git diff --check; git diff --stat.
## Graphics slice acceptance checkpoint - 2026-12-12

- Controls PR #23 is implemented and passed exact-head CI 9/9; owner physical controller and real-window mouse/glyph checks remain for the final playtest.
- Graphics code commit 1b7b229 on PR #25 passed exact-head CI 9/9. The fix tracks cmake/EmbedGpuShaders.cmake, installs the lowercase MSYS2 SDL3 package, and passes DXC explicitly into the MSYS2 CMake configuration.
- Windows MinGW Release build and project CTest 17/17 passed. Hidden D3D12 and Vulkan smoke passed shader application and Adaptive VSync -> Immediate -> VSync after controlled slow/fast UpdateSync intervals. The window stayed hidden/unfocused; this does not prove gameplay cadence or FPS.
- Graphics implementation and automated verification are complete. Defer visible shader/effect review, actual game cadence and 1080p/4K measurements to the final owner test. Do not claim 60 FPS based on this smoke.
- PR #25 remains open/draft; no merge.
- Next implementation slice per project order: audio, branch feature/cdos-audio, worktree C:\Users\Desktop\.codex\worktrees\aria-audio\caos-gba-recomp. Check its status and local instructions before editing.
- Preserve untracked .serena/ in this worktree.