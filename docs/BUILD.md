# Local build and verification

The supported development workflow is private generation from an exact legal USA ROM. Use a MinGW64 shell on Windows; Linux uses GCC/Clang and SDL2 development packages. See the root README for the one-command build.

```sh
cmake -S . -B build-host -DARIA_HOST_TESTS_ONLY=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-host --config Release
ctest --test-dir build-host -C Release --output-on-failure
python tests/test_build_local.py
python tests/test_scenario.py
node tools/quality/generate-dashboard.mjs --check
```

For a game build use `python scripts/build_local.py --help`. The pinned GBARecomp recompiler emits local AOT shards; CMake links the runtime only after they exist. CI uses synthetic ARM code, not game data. Do not distribute generated outputs.

Historical upstream technical notes: [phase 1](STATIC_RECOMPILATION_PHASE1.md), [phase 2](STATIC_RECOMPILATION_PHASE2.md), [phase 3](STATIC_RECOMPILATION_PHASE3.md). Their results are historical and do not prove a complete current campaign. The cleanroom BIOS is created after ROM verification; a missing or invalid ROM must not create one. The original input file is not modified.

## Optional SDL3 GPU presentation

The SDL3 GPU path is built when SDL3 3.4+ headers and DXC 1.8+ are available. SDL2-compat supplies the SDL2 ABI used by the pinned runtime and loads SDL3 behind the scenes; the playable package must include the matching `SDL2.dll` compatibility layer and `SDL3.dll`. A classic SDL2 runtime cannot provide the SDL3 GPU device to this bridge.

To make the graphics dependency mandatory, pass `-DARIA_REQUIRE_SDL3_GPU=ON` and set `SDL3_DIR` / `ARIA_DXC_EXECUTABLE` when CMake cannot discover them. DXC compiles the HLSL source to DXIL and SPIR-V during the build. Without the option, missing SDL3 headers leave the legacy renderer enabled and GPU settings unavailable.

Build the opt-in local benchmark with `-DARIA_BUILD_GPU_BENCHMARKS=ON`, then run it against the SDL2-compat and SDL3 runtime:

```powershell
cmake -S . -B build-gpu -DARIA_REQUIRE_SDL3_GPU=ON -DARIA_BUILD_GPU_BENCHMARKS=ON
cmake --build build-gpu --config Release --target aria_gpu_present_bench
build-gpu\aria_gpu_present_bench.exe 1920 1080 d3d12 crt
build-gpu\aria_gpu_present_bench.exe 3840 2160 d3d12 crt
build-gpu\aria_gpu_present_bench.exe 1920 1080 vulkan crt
build-gpu\aria_gpu_present_bench.exe 3840 2160 vulkan crt
```

For a backend/shader startup check that does not show or focus a window, build and run the hidden runtime smoke:

```powershell
cmake --build build-gpu --config Release --target aria_gpu_runtime_smoke
build-gpu\aria_gpu_runtime_smoke.exe d3d12
build-gpu\aria_gpu_runtime_smoke.exe vulkan
```

The smoke creates a hidden 640×480 window, validates the requested SDL3 GPU backend, applies the CRT shader to a streaming RGB24 frame, and submits one frame for each requested sync mode (Immediate, VSync, Mailbox and Adaptive). It reports the effective swapchain mode, waits for the GPU queue to idle, and checks that the window stays hidden and unfocused. It does not measure performance or prove visible pixel output, and it does not replace the foreground benchmark and game-window cadence checks. Ensure the matching SDL2-compat `SDL2.dll` and SDL3 `SDL3.dll` are on the runtime DLL search path.

The optional profile is `crt` by default; `authentic` measures the shader-free baseline, and `crisp`, `vibrant` and `stress` exercise additional effects. An optional final argument selects `vsync`, `immediate`, `mailbox` or `adaptive` (default `vsync`). Adaptive VSync samples the current display refresh interval and applies 20%/8% hysteresis; if SDL cannot report the refresh rate, it falls back to a 60 Hz interval. The benchmark opens a visible test window, renders a synthetic 240×160 RGB frame, warms up for 60 frames, records 300 more, and drains the GPU queue once after the measured batch. It checks foreground focus before and after every frame and after the GPU drain, and discards the run if focus is lost. Keeping the window visible avoids compositor throttling of occluded windows; draining once avoids serializing every present. It reports average GPU-drained frame time/throughput, p50/p95 CPU submit time (including any blocking in `SDL_RenderPresent`), and requested/effective swapchain sync modes, including effective-mode transitions during adaptive sync. Effective sync is reported only after SDL confirms a swapchain update. These describe the GPU presentation path, not total game-loop performance. Use the runtime presentation-cadence probe for the game-loop measurement. MMPX, OmniScale and ScaleFX-Hybrid currently approximate their named filters in one pass; they are not algorithm-for-algorithm ports.

### Measure cadence in the actual game window

The pinned GBARecomp host includes the `MC-WS-002` present-cadence probe. Set its environment variables in the same PowerShell session that launches the local game build. The host records `SDL_RenderPresent` entry gaps, blocking time and Windows DWM refresh deltas to a ring buffer, then writes the CSV when the window closes:

```powershell
$env:GBARECOMP_PRESENT_CADENCE = '1'
$env:GBARECOMP_PRESENT_CADENCE_DUMP = (Join-Path $PWD 'present-cadence.csv')
# Launch the selected local Release build and let gameplay run, then close it cleanly.
python .\third_party\gbarecomp\tools\analyze_present_cadence.py .\present-cadence.csv
```

The analyzer's default expected GBA frame period is 16.7427 ms. Keep the build foregrounded during capture; the CSV validates delivered present cadence and sync behavior for that run, while the GPU benchmark above isolates synthetic renderer cost. Repeat actual-game capture for each backend/profile that will be claimed; neither probe substitutes for visual inspection or the owner's final control test.

## Private incremental generation

Use `--reuse-aot` to opt into local content-addressed reuse under the selected build directory (`.local-build/private-aot/` by default). The key hashes the exact ROM, recompiler executable, game.toml and fixed generation parameters. Every output file must match its recorded SHA-256 before reuse. A changed or corrupt cache is never trusted; fresh generation is isolated, and the old entry is retained for diagnosis. Do not share, upload, or commit the cache; it contains ROM-derived code. No remote compiler cache is enabled. Actual speedup depends on the real ROM and local toolchain and has not been benchmarked here.
