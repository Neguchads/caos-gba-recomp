# Native UI design system

Reference: Dawn of Sorrow main at 0162a160caaca1f5082f5b5409c056822339df35, docs/UI_DESIGN_SYSTEM.md and tools/quality/generate-dashboard.mjs. That document proposes shared native cards and responsive controls; it is not proof that all components were shipped.

## Implemented slice

- Native Dear ImGui / SDL2 / recomp-ui, retaining the engine's own menu and action bindings. Gothic theme tokens applied before upstream scoped ImGui styling, setting-card backgrounds and focus borders, adaptive wrapped descriptions and compact header. No extra render stack.
- F1 edge-triggered toggle; Esc and Guide preserved. Ctrl+F1 loads slot 1, Shift+F1 saves; F2–F9 unchanged. Modified shortcuts are suppressed while the menu is open.
- CMake source adapters for the pinned GBARecomp host window and recomp-ui ImGui renderer, fails on missing/ambiguous anchors, outputs build-tree source, does not edit dependency or game shards. Host unit tests cover key policy; synthetic linkage tests compile actual adapter. UI is available only when the pinned UI dependency and SDL2 are enabled.
- Game-owned setting groups: HD Graphics, Gameplay & QoL, Assist & Cheats; stable keys retained. Engine built-in sections remain authoritative. Experimental features remain experimental.
- Public-facing SVG cards (light/dark) and responsive local HTML portal generated from quality/features.json. No screenshot fabricated.

## CDOS F1 visual parity target

The Home layout is being ported from the local CDOS native-menu reference in `assets/screenshots/imgui-menu-f1.png` in the sibling CDOS project. At 1920×1080, target a centered 1120×760 window with a compact crimson header, 220 px left rail, one navy bordered scroll panel, cyan section headings separated by rules, crimson selection/actions, rounded dark controls, a vertical scroll bar and a distinct footer. Home sections must not add nested bordered cards. This is a visual target; it does not authorize DS-only content or reuse of game assets.

Preserve Aria/GBA functions within the same hierarchy: eight tabs; live EN/PT-BR; ten state slots (1–5 shown first, 6–10 expandable); 32 KiB SRAM import/export with pre-write backup; F12 capture; pause/mute on focus loss; bounded EWRAM editor; quick cheat profiles. The first viewport keeps session/language, five slot rows and backup/capture in the reference order; import/export tools follow below. See the [dated spec](superpowers/specs/2026-12-09-cdos-f1-menu-port.md) and [slice roadmap](CDOS_PARITY.md).

Keep the host UI in the existing SDL2/ImGui runtime for slice 1. Generate narrow adapters from pinned sources in `.local-build`; do not edit `third_party/` or generated ROM code. The original image shows only the Home tab, so secondary-tab parity requires review against the described shared component style rather than a pixel comparison to this single capture.

## Follow-up acceptance

Test 480×320, 640×480, 960×640 and fullscreen; keyboard, mouse, controller Guide/navigation and focus, F1 hold/repeat, save/load shortcuts, no guest input while open, setting reload and save compatibility. Verify card readability, focus and appearance visually; the renderer applies the tokens before its own style stack. Expanded remapping, additional platform adapters, audio replacement and mod manager remain separate slices. Do not claim DS-only dual-screen layouts, Direct3D 12 or Vulkan for this SDL2 GBA runtime.

## Portal maintenance

Edit quality/features.json and run `node tools/quality/generate-dashboard.mjs`. The generator validates unique feature IDs, statuses and evidence and emits both theme variants, progress.json and the HTML portal. The host workflow checks generated files exactly. Do not assign percentages based on guesses. GitHub README displays SVG; download/open the HTML locally for reactive search and filters. It uses no network or framework for rendering.

The synthetic runtime CI also compiles the actual adapted renderer into an isolated ImGui context and exercises 480×320, 640×480, 960×640 and 1920×1080 layout smoke cases. This checks draw-data creation and bounds; it is not a human visual review or device-input proof.

CCOD-inspired settings search: the actual F1 renderer searches section, label, stable key and description with case/accent folding and all-word matching. Selecting a result navigates to the existing setting and scrolls to it; it never executes a grant or toggles a value. Keyboard text entry is isolated from guest navigation. Result selection is mouse-based in this slice; controller text entry and physical-device QA remain pending.

Metroid Dread Recomp reference (8567becc): keep one native menu stack, expose real runtime settings, separate session-only developer actions from player configuration. Developer & Stage Select is opt-in through an isolated profile; it stores local checkpoints rather than synthesizing game saves. Switch-specific graphics settings are intentionally not copied.

Persistent themes: Gothic (default), Tech/Cyan (Dread-inspired original palette), High contrast. The existing renderer consumes the selected variant through its own setting model; no extra UI framework. Developer location overlay shows mode/area/room/frame read-only, with independent preference per profile.

Developer checkpoint browser has read-only numeric area/room/count and explicit previous/next/refresh actions. The load action is disabled if no compatible local checkpoint is selected.
