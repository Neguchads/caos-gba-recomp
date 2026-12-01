# Local profiles and disposable playtesting

Use a locally built executable from the same development revision. The wrapper copies the executable, its game.toml and local DLLs into an isolated directory; it uses the original verified ROM read-only. The patched pinned runtime derives save-state slots from the battery path instead of the ROM path, and never removes the existing battery file to make a failed replacement succeed.

```sh
python scripts/launch_profile.py --exe .local-build/aria_recomp --rom /path/to/game.gba --profile original
python scripts/launch_profile.py --exe .local-build/aria_recomp --rom /path/to/game.gba --disposable --import-save /private/game.sav
```

Use .exe on Windows. A named profile lives in .local-profiles/profile-<id>-original by default; it has its own executable, settings, battery and states. A disposable session uses a temporary directory removed on normal wrapper exit, so imported saves are never edited in place. The original ROM is not copied. Do not run two sessions on the same profile. A stale .session-lock or .battery-write-lock left after a crash must be inspected and removed manually only when no writer is running. An existing save is never overwritten on import. The explicit save directory affects slot location; previous default saves next to the ROM remain compatible. No power-loss fsync guarantee is claimed.

## Data-only HD background pack (experimental)

Inspired by NocturneRecomp's asset-first model and CDOS profile isolation. Provide a local folder containing exactly the required two inputs: pack.json and background.hdbg. No native plugins, patches or executable code are loaded by this importer. Extra files are ignored. The HDBG file is 16-byte header (ASCII HDBG, little-endian uint32 width, height, channels=3) followed by packed RGB data. Width and height are 1..4096. Manifest format:

```json
{"format":1,"id":"my-background","rom_sha1":"abd71fe01ebb201bcc133074db1dd8c5253776c7","sha256":"<actual SHA-256 of background.hdbg>","kind":"hd-background"}
```

Use only original or authorized artwork. Add --asset-pack /private/my-pack to the profile launch. A pack-content hash is included in the profile namespace, so a changed pack does not reuse the original save directory. The validated file is staged in the runtime's existing HD background asset path; turn on HD atmospheric background in F1. The stock renderer stays default. This slice is a single background importer, not a full mod manager. Visual and ROM-backed save isolation remain unverified. Never publish the profile directories or user content.
