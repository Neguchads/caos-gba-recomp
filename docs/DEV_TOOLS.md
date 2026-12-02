# Developer tools and stage checkpoints

Reference: Metroid Dread Recomp 8567becc (Apache-2.0), dread/DESIGN.md; CCOD 77312ca docs/STAGE-SELECT.md. No external implementation code copied. Native GBA runtime remains authoritative.

Use a dedicated named test profile:

```sh
python scripts/launch_profile.py --exe .local-build/aria_recomp --rom /private/game.gba --profile dev-test --dev-checkpoints
```

F1 > Developer & Stage Select > Capture current area. During gameplay (mode 4) this records the current full machine state under the observed numeric area ID. Select an area ID and Load area checkpoint to restore it. This is full-state travel, including inventory, SRAM and progress, not a direct native transition. No prepopulated area files are shipped. Missing files and incompatible container headers/framing are refused; arbitrary corrupt device payloads are not guaranteed safe, so load only trusted local states; the menu does not write guest coordinates or room IDs. Enable only in an isolated test profile. Existing 10 state slots, rewind and fast-forward remain available. State capture occurs at the engine's normal dispatch boundary.

Pending: human-readable area/room mapping, verified original teleporter sequence, arrival/collision/camera checks, local fixture generation and real-ROM tests. Direct teleport preserving current progression is not implemented. Switch-specific Vulkan/DLSS/HDR and shader caching are not applicable to this SDL2 GBA runtime.

Location diagnostics can be enabled in F1 > Developer & Stage Select even without checkpoint mode. It shows observed numeric mode, area, room and frame. It does not expose writable guest memory.

## Checkpoint browser and state integrity

The native menu now enumerates only locally captured checkpoints whose GBAS header, ROM SHA-1, required section framing and embedded EWRAM area match the filename. Previous/Next cycles available entries; count, selected area and recorded room are read-only. Refresh scans the profile again. All disk state loads use a 16 MiB limit, reject symlinks and structural mismatches, and pass the same inspected bytes to the engine. All state writes use the sibling staging transaction. The engine does not validate every device payload before mutation; this is not a hostile-save sandbox. Only use your own trusted local states. Direct warp preserving inventory and campaign progression remains blocked on native transition evidence.
