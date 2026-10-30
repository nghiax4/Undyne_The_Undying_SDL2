# Progress

## Handoff

_Last updated: 2026-10-30_

### Current state

- **Branch:** `claude-refactor-big`, at the same commit as `main` and `origin/main` (`a5f3778`).
- **Uncommitted:** `CLAUDE.md`, `progress.md`, and `.claude/` are new and waiting for you to commit them.
- **Build:** `make desktop` compiles with no warnings and both CI scripts pass (checked 2026-10-30). The game itself wasn't launched.
- **Web:** can't be built on this machine because `emcc` isn't installed. Only the deploy workflow builds it.
- **Last code work:** the January 2026 migration of game objects to the `Transform` component, then the June 2026 Emscripten pin below.

### Next steps

Nothing is chosen yet. Ask what I want to work on. These are candidates, in no particular order:

- **iOS web bug:** the last commit (`a5f3778`) pinned Emscripten to 3.1.74 because the game didn't work on the latest iOS. Nothing in the repo says whether that fixed it, so test it on a device first.
- **Next step for the ECS refactor:** `Transform` is still the only component. `HelpText`, `SelectedMenuButtonContainer`, `VirtualController`, and the attack managers don't use it, and from a read of their code that looks reasonable, since they have fixed or no positions. Whether more components are worth adding is undecided.
- **Web optimization:** `make web` passes no `-O` flag, so the deployed build isn't optimized. Not yet checked whether this causes any real problem.
- **Stale CI check:** `scripts/check_attack_manager_files.py` looks for `Attack_<n>_Manager` files, which no longer exist, so it checks nothing.
- **CI doesn't compile:** `build.yml` only runs the check scripts, so a broken build isn't caught until the deploy on `main`.
- **Branch cleanup:** seven refactor and profiling branches have no commits missing from `main`: `entity_component_system_refactor`, `huge_refactoring_overall`, `huge_refactoring_attacks`, `refactoring_attacks`, `refactor/attack-factory-gemini`, `profiling/callgrind`, and `profiling/valgrind`. `emscripten_test_3` has 2 commits that aren't on `main`. `origin/master` is 78 commits behind `main`.
- **Stray file:** nothing in the tracked files refers to `shkw3lldn0se1.png` at the repo root.

### Open questions

- Did the Emscripten pin fix iOS?

## Session log

### 2026-10-30: Set up session handoff

- Added `CLAUDE.md` (session start, working habits, commands, layout), this file, and a Stop hook in `.claude/` that requires this file to be updated after files change.
- Decisions:
  - Docs only: no code or assets moved.
  - The habits apply to this repo only.
  - Clarifying questions are always asked, with no exceptions for now. You may dial this back later.
  - This file is tracked in git and keeps one growing log.
  - Claude runs read-only git commands only; you run anything that changes the repo.
- Tested the hook by piping sample input to it in a temporary folder; every path behaved correctly. It hasn't yet fired in a real session.
