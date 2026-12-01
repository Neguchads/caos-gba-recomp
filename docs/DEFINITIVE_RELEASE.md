# Definitive edition acceptance contract

## Evidence and scope
Use the original game as the behavioral oracle. Record commit, platform, ROM revision/hash (never the ROM), toolchain, commands, fixture provenance, observed mode/room, frame ranges, failures and raw non-sensitive logs. Unknown, implemented, smoke-tested and verified are distinct. Historical zero misses describe exercised paths only.

| Gate | Required proof | State at intake |
|---|---|---|
| Build | Clean Linux/Windows host and full pinned runtime build; local ROM AOT build | Pending |
| Legal | Project code license scope, dependency notices, asset provenance, no ROM/BIOS/shards/saves in distribution | Blocked |
| Native | Assert actual modes and zero misses/interpreted instructions; boot and deterministic traces | Pending |
| Campaign | Soma normal/hard, all bosses/endings, NG+, Julius, Boss Rush; no softlocks | Pending |
| Save | SRAM roundtrip, corrupted state rejection without mutation, rewind determinism, backups | Pending |
| Display | Native 240x160, VBlank 59.7275 Hz, widescreen HUD, culling, transitions and fallback; no stretch | Pending |
| Input/audio | Keyboard/controller remapping, glyphs, focus, hotplug, MP2K timing and volume | Pending |
| UX | Faithful defaults, opt-in enhancements, portable/local data paths, accessibility | Pending |
| Distribution | Local recompilation workflow, checksums, launcher schema validation, no game payload, clean install | Pending |

## Shared engineering references
- [CDOS](https://github.com/Neguchads/cdos-nintendods-recomp): explicit local input and save paths, schema-based launcher manifest, runtime feature evidence, widescreen regression categories.
- [CCOD](https://github.com/Neguchads/ccod-xbox-recomp): license scope, modding, packaging; no copying of placeholder release URLs or hashes.
- [CSOTN](https://github.com/Neguchads/csotn-saturn-recomp): pinned provenance and separate source/asset distribution.
- [CHAD Recomp](https://github.com/Neguchads/chad-recomp): requirement IDs, evidence and governance. Adopt concepts, not unrelated platform-specific source.

## Sequencing
1. Fix and validate existing host/runtime behavior before expansion.
2. Add deterministic local scenarios with real mode assertions and reference trace comparisons; no distributed saves.
3. Isolate host storage, settings, diagnostics and safe mod manifests. Use a data-only local override model first; no arbitrary native plugins by default.
4. Validate optional HD assets, soundtrack loop metadata, accessibility, Steam Deck, translations and Android separately. Do not advertise scaffolded options as working.
5. Promote only reviewed evidence to a release. Until licensing and local-generation packaging are settled, no public game executable or automatic release. Master is the existing release branch; do not rename it without an explicit migration.

## Known risks
The fork pins GBARecomp to 19ecf46aca5f306620e56f942e8e49a958320a14; README reports PolyForm Noncommercial 1.0.0. It is source-available, not OSI open source. No root license was found. Pinned GBARecomp LICENSE was read and confirms PolyForm Noncommercial 1.0.0; pinned cvaos LICENSE confirms MIT. recomp-ui LICENSE was not retrieved at its pinned path; audit remains open. Confirm project/upstream rights and remaining dependency terms before redistribution or license changes. Baseline commit describes tracked background PNG/BIN as extracted from the original game; candidate removes them, but historical objects remain. Do not rewrite public history without owner coordination. A rights review and approved local asset generation procedure are still necessary. The publication branch still contains historical extracted assets in its current tree; development excludes them. History-preserving reconciliation does not clear those rights or remove old objects.

## Verified development integration, 2026-12-01
PR #1 host matrix, PR #2 host matrix and Linux synthetic AOT/link, PR #3 host matrix and Windows/Linux synthetic desktop builds all passed. This closes the ROM-free build/link subgate only. Local real-ROM generation, mode checkpoints, campaign, state/rewind, display/audio parity, packaging and legal clearance remain open. PR #4 corrects the self-heal oracle semantics and adds optional CPU/memory state restore checks; verify with local ROM before claiming save-state parity.

Presentation follow-up uses the pinned cvaos map renderer (`code_080109F4.c`) and `EwramData_unk60` to correct the map grid and position. Host fixture tests both halves; it does not certify the full HUD or wide-screen gameplay.

License audit update: the recomp-ui pin 028fa5c238265090a6596d1256168bb0b69b0e60 is accessible through the renamed [RetroPortingToolKit/recomp-ui repository](https://github.com/RetroPortingToolKit/recomp-ui/blob/028fa5c238265090a6596d1256168bb0b69b0e60/LICENSE); its LICENSE is MIT. GBARecomp's nested arm-recomp-core pin 763b922f4912708d2704e7833f18addfbf8ddf33 also has MIT LICENSE. Root/upstream project authorization and complete redistribution audit remain unresolved.

## Consolidation review

PRs #10–#13 each passed nine host, synthetic runtime and security jobs. Host ASan/UBSan and zizmor do not constitute an exhaustive runtime or dependency vulnerability review. Real-ROM campaign, physical audio/input, save restoration, actual launcher and independent review remain open. The publication branch remains documentation-only until these gates and licensing are cleared. No release or generated game executable has been promoted.
