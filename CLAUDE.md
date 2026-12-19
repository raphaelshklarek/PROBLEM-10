# Notes for working on PROBLEM 10

Raphael's continuation of swtdr34mz's PROBLEM 10, for his own use on his own Mac. There are no public releases.

## What stays

- **No rebrand:** the name PROBLEM 10, the swtdr34mz tag on the panel, the company name, bundle ID and plugin codes
  (`Swtd` / `Pb10`) and all copyright / MPL-2.0 notices.
- **Never change or remove host parameter IDs** (`dsp/Params.*`; part B = `B_` + id): saved Live sets and the Push layout depend
  on them.

## Working rules

- Work on a branch. Commits may be pushed to our fork without asking (Raphael, 2026-12-20). Merge into `main` once he's happy
  with the change; he judges sound and look in Live first.
- Notes go under `## Unreleased` in CHANGES.md, one point per line. Change VERSION only when he asks.
- `origin` is our fork, `upstream` the original. Never push or open pull requests to `upstream`. When creating a PR with `gh`,
  name our repo (`-R raphaelshklarek/PROBLEM-10`): by default `gh` may pick the original.
- `common/` is a submodule from our fork of swtd-common. A change there is its own commit in that repo, pushed before
  the new submodule pointer is.
- `HANDOFF.md` is the original developer's design notes (German): background, not rules.

## Build, test, install

    cmake -B build -DCMAKE_BUILD_TYPE=Release -DPROBLEM10_PTEST=ON -DPROBLEM10_SNAPSHOT=ON
    cmake --build build --config Release --parallel 8
    build/problem10_engine_tests

- **Program tests and the snapshot tool write to the home folder.** Run them with `HOME` and `CFFIXED_USER_HOME` set to a throwaway
  folder that has `Documents` and `Library` in it, never against his real programs in `~/Documents/swtdr34mz`:
  - `build/Problem10ProgramTests_artefacts/Release/Problem10ProgramTests`
  - `build/Problem10Shot_artefacts/Release/Problem10Shot out.png 1` (a picture of the panel), or
    `Problem10Shot menu out.png [window width]` (the open program list, and where it sits under the display), or
    `Problem10Shot write out.png` (the write window; also tests typing, Enter and Esc)
- **Install** every finished build without asking (Raphael, 2026-12-20), once the tests pass and only while Live is closed. Copy the bundle from `build/Problem10_artefacts/Release/`, sign the copy
  (`codesign --force --deep -s - <bundle>`; the build leaves it without a valid signature), then replace:
  - `/Library/Audio/Plug-Ins/VST3/SWTDR34MZ/PROBLEM 10.vst3`
  - `/Library/Audio/Plug-Ins/Components/PROBLEM 10.component`, then check it with `auval -v aumu Pb10 Swtd`
- The original 1.3 is kept in `~/Music/Plugin builds/PROBLEM 10/`. Don't touch it.
