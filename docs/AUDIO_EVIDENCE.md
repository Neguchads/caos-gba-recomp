# Audio evidence and replacement architecture

Source reference: pinned GBARecomp 19ecf46aca5f306620e56f942e8e49a958320a14, src/runtime/host_window.cpp, src/gba/mod_audio.h, tests/mod_audio/test_main.cpp and tests/runtime/audio_drc_test.cpp. CCOD audio audit and Prime Recomp audio diagnostics motivate measuring the actual host transport before changing it.

The GBA engine owns mono S16 PCM at 65,536 Hz, a host-rate clock bridge or explicit direct SDL queue, and a bounded trusted mod mixer. Keep the original path authoritative. The stock game build has GBARECOMP_ENABLE_MODS=OFF. Do not load untrusted native plugins.

## Local device evidence

Build with the verified local ROM, then launch a disposable profile with diagnostics. Capture a single process log for at least several seconds of active gameplay (probe prints every 120 producer pushes).

```sh
python scripts/launch_profile.py --exe .local-build/aria_recomp --rom /path/to/game.gba --disposable --audio-probe > audio-probe.log 2>&1
python scripts/audio_evidence.py --log audio-probe.log --report audio-evidence.json
```

Optionally set --max-underruns to a chosen post-first-window threshold; exit 2 indicates threshold failure. Exit 1 means missing/malformed evidence, exit 0 means report generated and any selected threshold met. The report excludes log text, paths and PCM. It distinguishes bridge and direct measurements, rejects mixed sessions and nonmonotonic counters, and records the log SHA-256. No audio is captured or uploaded. Bridge counters measure underrun, overflow and correction behavior; direct mode also reports PCM amplitude. Neither proves audible output or game soundtrack fidelity.

CI runs pinned mod_audio_tests (bounded PCM mixer, lifecycle, clipping) and audio_drc_tests (clock correction) with synthetic/ROM-free inputs. These are not audio-device tests.

## Remaining work

Verify original audio across title, exploration, boss, pause, transitions, fast-forward, rewind and savestate restore on real devices. A future replacement pack must map verified game song events, retain native SFX semantics, use bounded trusted producer callbacks and reset/restart correctly on save-state load. No guessed song offsets, arbitrary DLL loader or blanket native-mix muting. User-owned assets only. No claim of FLAC/OGG playback or music replacement in this slice.
