# Changelog

## Unreleased

- Correct the SRAM read and verify routines mapped into IWRAM and guard their mapping in CI.
- Add a private runtime check for SRAM copies and pointers after boot.

- Add verified Thumb entries used by the local gameplay replay to reduce interpreter fallback.
- Add a reproducible input-only replay generator for the first playable room.
- Prepare a private RecompLauncher staging workflow for the updated local build.
- Include the dynamically loaded SDL3 and libiconv dependencies for MSYS2's SDL2 compatibility layer, with available license notices.
