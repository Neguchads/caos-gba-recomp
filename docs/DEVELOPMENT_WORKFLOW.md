# Development workflow

Start each change with an observable result. Record the requested behavior, compatible inputs, edge cases, existing behavior to preserve and acceptance checks. Tie the spec to a single PR. For a CDOS slice, use its section in the parity roadmap. For a small fix, use the PR description. Link any detailed design under docs/.

1. Fetch origin and branch from the current origin/development. Confirm that the current topic has the expected upstream and that pending changes belong to this task.
2. Inspect the entry point, architecture, tests, and pinned interfaces. Record evidence for game-specific offsets or behavior. Describe the boundary affected by the change.
3. Implement the smallest complete path. Keep game data and machine paths local. Put new code with its owning subsystem and use existing adapters around pinned libraries.
4. Verify the acceptance scenarios. Run the relevant CTest and Python checks. For runtime and UI changes, verify the built executable when practical. Record observed results, revision, environment and any unverified criteria.
5. Update the roadmap and handoff in the same branch. Open one PR for the agreed scope. Merge after review and verified CI, then fetch and fast-forward local integration refs.

## Directory ownership

| Path | Contents |
|---|---|
| src/ | Host application and subsystem code, including config, core, gameplay, graphics, input and UI |
| cmake/ | Build integration and narrow adapters for pinned dependencies |
| third_party/ | Pinned Git submodules |
| symbols/ | Verified symbol metadata and provenance |
| tests/ | Host, runtime and script tests |
| scripts/ and tools/ | Build, audit and development tooling |
| docs/, ROADMAP.md and HANDOFF.md | Specifications, architecture, progress and resume points |
| .github/ | Pull request template and CI |
| logs/verification/ | Local verification records, ignored by Git |
| .local-build/ and .local-profiles/ | Local build output and isolated runtime profiles, ignored by Git |

The parent GBA workspace owns external tools, ROM dumps, BIOS, backups and scratch builds. The repository holds redistributable source and documentation. Keep upstream submodule revisions equal to the gitlinks in the checked-out commit.

## Synchronization

Use `git fetch --prune origin`, `git branch -vv` and `git status --short --branch` to inspect refs. Local development, master and pushed topic tips should match their corresponding remote tips at a checkpoint. Use fast-forward updates when a local branch is behind. Investigate ahead or diverged branches before changing them. Preserve unrelated local work.

The publication and integration branches serve different purposes. Compare each local ref with its upstream, and verify server rules through GitHub. CI, branch protections and repository permissions are GitHub settings. Builds, ROMs, personal profiles and evidence stay local.
