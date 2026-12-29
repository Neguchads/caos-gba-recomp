# AriaRecomp 0.1.0-rc.2

Local release candidate, 2026-12-18. The binary is generated locally from the owner's verified USA v1.0 ROM. Do not distribute the generated executable or ROM.

## Changes

Additional verified Thumb entries reduce interpreter fallback in the gameplay route. An input-only replay generator reproduces the route to the first room.

## Installation

Build with `scripts/build_local.py` using your own verified ROM. Stage the executable with `python scripts/package_recomplauncher.py --exe .local-build/aria_recomp.exe --output .local-build/release-0.1.0-rc.2` in a new directory. In RecompLauncher, choose Add a build, select that directory, and provide the original USA v1.0 ROM. Saves use the launcher's data directory.

## Verification and limits

The Release build passed 13 selected CTest checks and 26 Python checks. The previous candidate reached a playable room in a 16,500-frame window run. Its last 1,500 frames averaged 16.770 ms across instrumented phases, approximately 59.63 FPS. This is a phase estimate on one Windows 1080p/60 Hz system.

The rc.2 executable was built and staged locally. Its runtime launch remains unverified because Windows displayed an initialization error before application logging in the test environment. Actual RecompLauncher operation and physical input still need validation. No public release has been published. Licensing and redistribution review remain open.
