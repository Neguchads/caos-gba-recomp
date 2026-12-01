# RecompLauncher local integration

SDK reference: [e6430cab](https://github.com/elripalda/RecompLauncher-SDK/tree/e6430cab2579e50f953e04c79e25f55234e877b8). Build locally from a verified ROM, then:

```sh
python scripts/package_recomplauncher.py --exe .local-build/aria_recomp --output .local-launcher
```

Use .exe on Windows. In RecompLauncher choose Add a build and select the folder. The manifest passes the original ROM and a dedicated data/saves/player.sav path. State slots use the battery path. The installation contains generated native game code and must not be redistributed. No hosted build or auto-prepare distribution is claimed. The local contract tests exercise staging and manifest identity; actual launcher application validation remains pending.
