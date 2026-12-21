# CDOS F1 Menu Port for AriaRecomp

**Date:** 2026-12-09
**Status:** Implementation and automated checks pass; final owner runtime and gameplay checks are deferred.
**Scope:** Slice 1 in [the CDOS parity roadmap](../../CDOS_PARITY.md), tracked by PR #17.

## User request

Reproduce the visual appearance of the existing Castlevania: Dawn of Sorrow (CDOS) F1 menu inside the Aria of Sorrow GBA recompilation and provide the menu's intended functions. The reference is the CDOS native-menu capture (`assets/screenshots/imgui-menu-f1.png` in the local CDOS project). The reference is a visual target, not a command to copy DS-only features or assets.

## Constraints

- Keep the existing SDL2 + Dear ImGui renderer and pinned GBARecomp interfaces for this slice. Make changes through guarded CMake source adapters; do not edit `third_party/`, generated ROM code, ROMs, BIOS files or saves.
- Retain the GBA runtime's eight tabs and ten state slots. Show slots 1–5 in the initial Home view and keep slots 6–10 accessible.
- Menu language is English or Brazilian Portuguese. Game text translation is deferred until a compatible local translation mod is identified.
- Work in slice order **1, 3, 2, 5, 4, 6**, one branch and PR per slice. Finish implementation and automated verification before moving to slice 3. Collect owner-run physical/gameplay checks after all slices, as requested.
- Apply the project skill [`cdos-f1-parity`](../../../.agents/skills/cdos-f1-parity/SKILL.md) and the `spec-to-proof` workflow for the verification record.

## Visual acceptance

At 1920×1080, match the reference's centered 1120×760 window, compact crimson `CASTLEVANIA` header, dark navy panels, cyan section headings, crimson selected tab/actions, rounded controls, left tab rail, scrollable bordered content area and separate controller-hint footer. The native runtime may retain its eight Aria tabs and GBA-specific content while preserving this visual hierarchy.

The Home view should use this order: session and language; quick save slots 1–5 as one slot per row with `[Empty]`/`[Present]` status and Save/Load actions; save backup and F12 capture; then the additional SRAM import/export tools. Slots 6–10 remain reachable through a clear expansion control and normal controller navigation. EN/PT-BR changes must apply live to all built-in and Aria-owned menu text.

## Functional acceptance

1. Eight tabs render in the approved order, and action glyphs reflect keyboard, Xbox, PlayStation and Nintendo input families.
2. Ten state slots save/load correctly; each row's Load availability reflects that row's slot file even when another slot is selected.
3. `.sav` import requires exactly 32 KiB, creates a SHA-256 backup of live and disk saves before replacement, updates active SRAM and flushes it. Export writes only to a new local `.sav`.
4. F12 produces a screenshot in the runtime's screenshot directory.
5. Pause and mute independently follow their persisted focus-loss settings; the window and menu remain responsive while automatically paused.
6. EWRAM edits are bounded to `0x02000000..0x0203FFFF`, are staged, and apply at a gameplay frame boundary behind the cheat gate.
7. Normal and Training quick cheat profiles invoke their real configuration callbacks.

## Verification and owner checks

Automated verification (Windows MinGW Release, tested commit `2ab0e4d`): full target build passed; focused NativeMenu, SaveInterop, SettingsRows, MenuSearch and CheatsQol tests passed 5/5; full CTest passed 44/44; branch policy passed 4/4; launcher security tests passed 3/3; repository policy audit reported 147 tracked paths and zero violations; all nine GitHub CI jobs passed. Generated runtime source contains the focus-pause predicate; `git diff --check` passed. See `logs/verification/2026-12-09-cdos-f1-menu/verification.md` for commands, retries and limits.

Owner checks deferred to the end of the six-slice roadmap: visual comparison in the real game window; physical controller glyphs/navigation; restart with persisted locale; F12 file; focus-loss pause/mute and recovery; save/load state; valid and invalid `.sav` import/export and backups; in-game bounded RAM write; Normal/Training profiles.

## Current finding

The focus-pause predicate is now composed with the runtime's existing manual pause loop, which continues pumping events and presenting the last frame; the same-thread focus path was independently reviewed. The per-slot Load button now trusts the row's save-state mask instead of the currently selected slot, and its regression fixture checks the case where slot 4 exists while selected slot 9 or 2 is empty. Home sections now draw headings and separators in the single scroll panel, matching the CDOS hierarchy. A real runtime window was launched, but the computer-use helper failed to activate it twice, so the screenshot and rendered visual comparison remain unverified for the final owner test.

After PR #17 has current evidence, continue with the already-open controls PR #23 and its dedicated worktree. Audit that branch before making changes; do not create a duplicate controls PR.
