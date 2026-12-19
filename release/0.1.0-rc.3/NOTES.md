# AriaRecomp 0.1.0-rc.3

Local release candidate, 2026-12-18. Generated from the owner's verified USA v1.0 ROM. The private package is in `.local-build/release-0.1.0-rc.3`. Do not distribute the generated executable or ROM.

## Changes

Verified Thumb entries reduce interpreter fallback in the gameplay route. Packaging now includes the SDL3 and libiconv runtime dependencies dynamically loaded by the MSYS2 SDL2 compatibility layer.

## Installation

Build locally with `scripts/build_local.py` using your own verified ROM. Stage into a new directory with `python scripts/package_recomplauncher.py --exe .local-build/aria_recomp.exe --runtime-dir C:/msys64/mingw64/bin --output .local-build/release-0.1.0-rc.3`. In RecompLauncher Developer tools choose Add a build, select the folder, and provide the original USA v1.0 ROM.

## Verification and limits

The Release build passed 13 selected CTest checks and 28 Python checks. The manifest passed the pinned SDK schema and an isolated test of the launcher's input validation code. The standalone smoke test created a 32 KiB save in a disposable copy. A direct Windows window run presented 16,500 frames with only System32 on PATH. Its last 1,500 instrumented frames averaged 16.762 ms across measured phases, approximately 59.66 FPS. This estimate covers one 1080p/60 Hz system and simulated input. Captures at frames 16,000 and 16,500 show movement through the room.

The actual RecompLauncher Add a build and Play flow, physical controls and wider campaign coverage remain unverified. No public release has been published. Redistribution requires licensing review and must exclude ROM-derived code.

## Atualização RecompLauncher — 2026-12-19

A candidata foi adicionada à biblioteca local do RecompLauncher 0.95.0-beta.2. O launcher identifica uma build local, indica quatro itens para conferir e não encontra save. A ROM USA local confere com o SHA-1 do projeto. O passo Play não foi iniciado. Nada foi enviado ao catálogo público nem publicado como release.
