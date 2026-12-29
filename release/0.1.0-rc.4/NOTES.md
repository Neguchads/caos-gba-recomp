# AriaRecomp 0.1.0-rc.4

Private Windows release candidate, 2026-12-19. The local package is in `.local-build/release-0.1.0-rc.4`. It contains generated game code and must not be distributed.

## Changes

- Correct the SRAM read and verify IWRAM mappings and their Thumb entry points.
- Add a mapping regression test and a headless runtime check of the copied routines and pointers.

## Verification

Windows MinGW Release build and 13 selected CTest checks passed. The local Python checks passed. A 600-frame boot with the verified USA ROM confirmed that both IWRAM copies match the ROM and the function pointers are `0x03002141` and `0x030021E1`. The private package passed standalone startup and created a 32 KiB save in a disposable copy.

Executable SHA-256 `58489C3C5C27DA9C35F3EA2762745E1CF553ABB7796BE28247097F3CA7A3994A`.

## Remaining checks

Save at a statue, close the game, restart and load the slot. Physical controls and full campaign coverage remain unverified. Public distribution remains subject to the legal and release gates in `docs/DEFINITIVE_RELEASE.md`. No package or ROM is attached to GitHub.
