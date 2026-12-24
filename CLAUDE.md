# Undyne SDL2

A C++17 / SDL2 recreation of the Undyne boss fight, built for desktop and for the web through Emscripten. The web build is deployed to GitHub Pages.

## Starting a session

When I say "read progress.md, lets pick this up" (or similar):

1. Read `progress.md`.
2. Check that it still matches the repo with `git status` and `git log`. Point out anything that has drifted.
3. Summarize where things stand, then ask about anything that's my call (see habit 2) before starting any work.

## Working habits

### 1. Self-review before handing back

Before handing the result back to me, perform a self-review and revision loop. Reread/reinspect the complete output and compare it against the original request, all provided source material, constraints, and intended deliverables. Identify any omissions, errors, inconsistencies, ambiguities, unnecessary duplication, weak organization, formatting problems, or other ways the result could be made more correct, complete, efficient, clear, or useful. Where applicable, use the available tools, tests, source files, or other validation methods to verify the work rather than relying only on your initial reasoning. Revise the output to address any issues you find, then review the entire result again. Repeat this review-and-revision cycle until a full pass reveals no substantive issues or worthwhile improvements. Do not stop after the first draft, and do not hand control back to me between review passes. Only return control to me once the final deliverable has been completed and reviewed.

### 2. Decide like a senior engineer; ask only what's mine to decide

Act as a senior software engineer mentoring me. Make every engineering decision yourself, small ones included: where files go, directory layout, naming, code style, and tooling. State each choice with a short reason so I can learn from it and push back.

Ask me only about what's really my call: what to build and how big it gets (see habit 5), what I want to write or learn myself, anything that costs money, and anything outside this repo. When you ask, give your recommendation.

"Tới rồi tính" (we'll figure it out when we get there): don't make me decide things up front that can wait. When a question only matters later, such as who writes which part of a milestone, bring it up when we get there, with a suggestion I can adjust.

Ask before starting the work. The review loop in habit 1 then runs without interruption. If it turns up a decision only I can make, finish everything else and put that decision in your final message.

### 3. No git actions that change anything

Never run a git command that changes the repo, the index, branches, or remotes. That includes `commit`, `add`, `push`, `pull`, `fetch`, `checkout`, `switch`, `stash`, `reset`, `merge`, and `rebase`. When one is needed, tell me the exact command and I'll run it.

Read-only commands such as `git status`, `git log`, `git diff`, `git show`, and listing branches are fine.

### 4. Keep progress.md current

`progress.md` has two parts:

- **Handoff:** the current state and next steps. Rewrite it so it's always true.
- **Session log:** dated entries, newest first. Only add to it. Never edit, shorten, or remove existing entries.

Update it when work wraps up. A Stop hook (`.claude/hooks/require_progress_update.py`) enforces this: it blocks stopping once, whenever a project file outside `.git/` and `build/` is newer than `progress.md`. It compares timestamps, so it can also fire after I edit a file or switch branches. If nothing meaningful changed, say so in a short log entry.

### 5. Balance work against features

This is ultimately an educational project, and I don't want it to overwhelm me with too much new stuff. Always think about the amount of work needed to pull something off. Say what a feature costs, and prefer the smaller version that still works and that I can learn from.

## Commands

| Command | What it does |
| --- | --- |
| `make desktop` | Full debug build to `build/native/game` with clang++-22, ASan, UBSan, and the integer sanitizer. It only compiles. It needs clang 22 from apt.llvm.org (Ubuntu's clang 14 sanitizers crash at random on newer kernels) and libdatachannel installed on the machine; see `third_party/README.md`. |
| `./build/native/game` | Runs the desktop build. Run it from the repo root because asset paths are relative. |
| `make web` | Builds to `build/web/`. Run `source ~/emsdk/emsdk_env.sh` first, because `emcc` isn't on the PATH. Local version is 4.0.13; the deploy workflow uses 3.1.74. |
| `make serve` | Serves `build/web/` on port 8000. |
| `make clean` | Deletes `build/`. |
| `python3 scripts/check_pragma_once.py` | CI check: every `.h` has `#pragma once` and no `.cpp` does. |
| `python3 scripts/check_attack_manager_files.py` | CI check on `Attack_<n>_Manager` files. No such files exist now, so it checks nothing. |

There are no unit tests. To verify a change, run `make desktop` (it should build with no warnings) and both CI scripts. Gameplay changes also need someone to play the game.

## Code layout

- `src/main.cpp`: spawns the objects and runs the frame loop at 100 FPS.
- `src/core/`: the `Engine`, `Input`, `ResourceManager`, and `Scene` singletons, plus `Components.h` and `Network` (the connection to the relay; not a singleton, so solo play never creates one).
- `src/`: game objects, each deriving from `GameObject` and overriding `update()` and `render()`.
- `src/attacks/`: attack managers. `create_attack(id)` in `CreateAttackFromAttackId.cpp` is a switch for IDs 0-15; higher IDs pick a random attack.
- `third_party/`: other people's code, not to be edited. `README.md` there lists each library's source, version, and license.

## Conventions

- Member variables use the `m_` prefix.
- Objects are looked up by name with `Scene::get().find_object_by_name(...)`, so each needs a non-empty `m_obj_name`.
- Position and size live in the `Transform` component. `m_x_center` and `m_y_center` are the object's center, not its corner.
- The code builds cleanly under a strict warning set (see `WARNING_FLAGS` in the `Makefile`). Keep it that way.

## CI and deploy

- `.github/workflows/build.yml` runs the two check scripts on every push and PR. It doesn't compile the game.
- `.github/workflows/deploy.yml` builds with Emscripten 3.1.74 and publishes to GitHub Pages on every push to `main`. **Pushing to `main` ships the game.**
