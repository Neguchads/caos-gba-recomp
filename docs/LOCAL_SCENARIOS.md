# Local mode-aware acceptance scenarios

The old sweep was not a full playthrough. The pinned cvaos struct defines gameMode at EWRAM +0x10, stage +0x11, currentArea +0x9E, currentRoom +0x9F and currentCharacter +0x13266. References: cvaos commit bc23d849d578c35ae12a5cec4e66549c3021a5be, include/structs/ewram.h and include/constants/main.h. The runtime's run_frames command advances real frames with active-low GBA inputs.

Create a private JSON scenario with name and steps. Every step has frames (1..3600), keys (0..1023), and optional expect object containing mode, stage, area, room or character byte values. Final step must assert mode. Mode values: title 1, main menu 2, gameplay 4, game over 5, credits 6, intro 7, Boss Rush menu 8. Character 0 Soma; >=1 Julius per cvaos. Do not interpret mode as difficulty; additional verified predicates are required for Hard and NG+.

Example *format only*, not a verified title route:

```json
{"name":"candidate title checkpoint","steps":[{"frames":600,"keys":1023,"expect":{"mode":1}}]}
```

Run after building with your legal ROM:

```sh
python scripts/run_scenario.py --exe .local-build/aria_recomp --rom /path/to/game.gba --scenario /private/scenario.json --report /private/report.json
```

Optional --save-fixture accepts a private 32 KiB SRAM copy. The runner stages a new copy for each replay, isolates exe-side config and saves, asserts exact frame progression, rejects missing counters or wrong mode, requires FULLY_STATIC with zero interpreted, healed and overlay counters and compares observed checkpoints over two runs. Report contains hashes and observations, not ROM or save contents. It is not a complete-state determinism proof.

Next: record real navigation routes and fixture provenance for each mode/boss/ending, confirm difficulty and unlock predicates from pinned symbols, extend to independent emulator traces and atomic state/rewind round trips. Do not fabricate fixture content or mark campaigns complete from this harness alone.

Use `--verify-state` to save a private checkpoint, advance five frames, restore it, compare CPU registers and SHA-256 hashes of EWRAM/IWRAM/VRAM/palette/OAM, then reject a malformed state and check for mutation. No complete-hardware-state or rewind claim follows. `native_calls` is the overlay self-heal call counter at the pinned engine revision; a fully-static run requires zero, not a positive count.

MinishCapRecomp-inspired stronger oracle: `--verify-state` also requires byte-identical serialized state after save/load/save and matching CPU/memory observations after replaying the same five frames. Any difference fails closed. Real-ROM evidence is still required; mock tests only validate the oracle.
