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
