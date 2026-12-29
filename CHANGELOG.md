# Changelog

## Unreleased

- Integrate the SDL3 SDL_GPU video presenter for D3D12 and Vulkan, including generated DXIL/SPIR-V shaders, video presets, filters and synchronization settings. Local Release build and focused tests pass; actual visible output and 1080p/4K performance remain for the owner's final test.
- Correct the SRAM read and verify routines mapped into IWRAM and guard their mapping in CI.
- Add a private runtime check for SRAM copies and pointers after boot.

- Add verified Thumb entries used by the local gameplay replay to reduce interpreter fallback.
- Add a reproducible input-only replay generator for the first playable room.
- Prepare a private RecompLauncher staging workflow for the updated local build.
- Include the dynamically loaded SDL3 and libiconv dependencies for MSYS2's SDL2 compatibility layer, with available license notices.
