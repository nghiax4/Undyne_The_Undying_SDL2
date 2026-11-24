# Progress

## Handoff

_Last updated: 2026-11-24_

### Current state

- **Branch:** `online-multiplayer` (renamed by you from `claude-refactor-big`), one commit ahead of `main` (`b4107b4`, which adds `CLAUDE.md`, `progress.md`, and `.claude/`). That commit wasn't on GitHub when checked on 2026-11-24 (GitHub has only `main`). Code is unchanged from `main` (`a5f3778`). `CLAUDE.md` and `progress.md` have uncommitted edits.
- **Build:** `make desktop` compiles with no warnings and both CI scripts pass (checked 2026-10-30). The game itself wasn't launched.
- **Web:** Emscripten 4.0.13 is in `~/emsdk` but not on the PATH, so run `source ~/emsdk/emsdk_env.sh` before `make web` (builds successfully, not yet opened in a browser). The deploy workflow uses 3.1.74. You report the live game works on the latest iOS, and you think the pin to 3.1.74 is what fixed it, so local and deployed builds may behave differently on iPhones.
- **Last code work:** the January 2026 migration of game objects to the `Transform` component, then the June 2026 Emscripten pin below.

### Nothing running on AWS

The temporary play server from 2026-11-24 and its security group and key pair are deleted (see the Session log), so nothing from this project is running or billing.

### Next steps

**Current task: online multiplayer, simultaneous version.** The practice run is done (see the Session log). Next: Claude guides you through building it in this repo as if it hadn't been done, without spoiling steps unless you ask. No multiplayer code is in this repo yet.

How the guide runs (decided 2026-11-24, "tới rồi tính"): who writes each part and how much help you get are decided at the start of each milestone, not up front. Claude suggests a split and you adjust. Each milestone is cut into steps of about 15-30 minutes that each end with something working and tested, so a session can stop at any step.

How it plays (decided 2026-11-12 and 2026-11-24; it replaced an earlier turn-swapping design with a live view):

- Two players on different devices play the same fight at the same time. Each device runs its own copy of the game, so neither player has input delay.
- Both get the same attacks because both seed the random numbers from the room code, plus the attack number, so a small drift in one attack can't carry into the next. Small drift between the devices is accepted.
- Each attack starts once both players have pressed Enter. The battle box shows "* Waiting for partner..." meanwhile.
- Each player has separate HP, and both show under the battle box, each in that player's soul color. There's no win or lose state: HP can go negative and play continues until someone leaves.
- Each device sends where its heart is (and its shield in green mode), only when something changed. The partner's heart and shield are drawn see-through.
- Accepted quirk: some attacks aim at your own heart, so each screen's spears follow a different player, and the partner can look like they're dodging spears that aren't there.
- Soul colors: the room creator is red, the joiner is yellow (Justice), on both screens. In green mode your own heart still turns green; the partner's keeps its red or yellow. Colors come from one white copy of the heart sprite (`sprites/soul_white.png`), tinted with `SDL_SetTextureColorMod`.
- Players connect with a private room code or link. Solo play stays. Multiplayer is web only; the desktop build stays solo. A disconnect ends the match, with no reconnecting.
- Phones drop the connection when you switch apps, for example to send the invite link. So while a room waits for its second player, the relay holds it for 60 seconds after the creator drops, and the creator's game reconnects by itself with "rejoin <code>", retrying for up to 10 seconds. A joiner who arrives while the creator is away gets "waiting". Once the match has started, a drop still ends it. The relay also checks every 5 seconds that connections are alive.
- The devices connect through a small Python WebSocket relay on EC2, reachable over `wss://` because the game is served over HTTPS. The server must be easy to turn off, and solo must keep working while it's off. Rewriting the relay in C++ later is an optional learning project.

Build plan (each milestone leaves something working):

1. **Relay server:** a Python program that passes messages between two players in a room. Test with a small script.
2. **Game connects:** a small C++ wrapper around `emscripten/websocket.h`, with nothing added to the desktop build. Two tabs exchange a message.
3. **Lobby:** Solo, Create room, and Join room in HTML in `web_templates/shell.html`. Solo must still work. Includes holding the room and reconnecting while waiting, for phones.
4. **Same attacks, started together:** a shared random seed, and "ready" messages so an attack starts once both pressed Enter.
5. **See your partner:** send heart and shield positions and HP, draw the partner's see-through and tinted, and show both HPs.
6. **Disconnects:** show a message and end the match.
7. **Go online:** EC2, `wss://`, the off switch, and a real iPhone test on the deployed build (Emscripten 3.1.74).

Practice run size: about 460 added non-blank lines in `src/` (about 370 of them in the three new parts: the network wrapper, the multiplayer session, and the partner's heart), plus the relay (about 160 lines) and lobby. That's less than the turn-swapping version's roughly 740. Data: one moving player sent about 1 KB per 10-second attack; a player standing still sends almost nothing.

Practice folders: `~/undyne_sdl2_solution` (current version) and `~/.undyne_dryrun_tools` (test tools, about 3 GB, plus `turn_swap_backup` with the old turn-swapping code). Don't open the solution or show its code during the guide unless you ask. All can be deleted once the guided run is finished. Any future AWS commands need your approval, and must never touch your existing AWS project. The real iPhone test can only be done by you.

Milestone 1 setup (decided 2026-11-24): the relay's Python environment is a venv outside the repo at `~/.venvs/undyne-relay`, with `websockets` pinned in `server/requirements.txt`, the same file EC2 installs from in milestone 7. Neither exists yet, and `websockets` isn't installed. Planned steps: set up the venv, a relay that echoes messages, rooms with codes, then a test script.

Decisions and checks for milestone 7:

- A stopped instance loses its public IP without a paid Elastic IP, which changes its free hostname, so the game's relay address would need updating and redeploying after each restart. Reusing your existing instance, or an Elastic IP, avoids this. Decide when we get there.
- A new always-on instance would cost roughly $7.40/month: about $3.07 for the instance, $3.65 for the IP, and $0.64 for the disk (disk figure from memory).
- iPhone test on the deployed build: repeat what the practice run confirmed on your iPhone. The room should survive switching apps to send the invite link, and sound should come back after a tap.

Other candidates, in no particular order:

- **Next step for the ECS refactor:** `Transform` is still the only component. `HelpText`, `SelectedMenuButtonContainer`, `VirtualController`, and the attack managers don't use it, and from a read of their code that looks reasonable, since they have fixed or no positions. Whether more components are worth adding is undecided.
- **Web optimization:** `make web` passes no `-O` flag, so the deployed build isn't optimized. Not yet checked whether this causes any real problem.
- **Stale CI check:** `scripts/check_attack_manager_files.py` looks for `Attack_<n>_Manager` files, which no longer exist, so it checks nothing.
- **CI doesn't compile:** `build.yml` only runs the check scripts, so a broken build isn't caught until the deploy on `main`.
- **Branch cleanup (far future, not now):** you decided to leave the old branches stale and hopefully delete them someday. Before deleting, note what's below. Seven refactor and profiling branches have no commits missing from `main`: `entity_component_system_refactor`, `huge_refactoring_overall`, `huge_refactoring_attacks`, `refactoring_attacks`, `refactor/attack-factory-gemini`, `profiling/callgrind`, and `profiling/valgrind`. `emscripten_test_3` has 2 commits that aren't on `main`, and one of them (`6660d29`) exists only on this machine. `emscripten_test` and `emscripten_test_2` each have 1 commit that isn't on `main`. `master` no longer exists on GitHub; only a stale local `origin/master` reference remains.
- **Pragma check breaks on a venv:** `scripts/check_pragma_once.py` scans every folder, so a `.venv` inside the repo makes it fail. Keeping the venv outside the repo avoids this for now.
- **Stray file:** nothing in the tracked files refers to `shkw3lldn0se1.png` at the repo root.

## Session log

### 2026-11-24: Changed how Claude asks questions; set up the guided build

- Session start check: `progress.md` matched the repo, with nothing drifted.
- Rewrote habit 2 in `CLAUDE.md`, with your OK: Claude makes engineering decisions itself, as a senior engineer would (file layout, naming, code style, tooling), says why, and only asks about what's really your call. It also adds "tới rồi tính": questions that can wait are raised when they matter. Session-start step 3 now points to habit 2. This replaces "always ask a lot of clarifying questions".
- Decided: who writes each part is settled milestone by milestone; steps are sized for 15-30 minutes; the relay's venv lives at `~/.venvs/undyne-relay` with `server/requirements.txt`.
- Handoff fix: the milestone 7 iPhone check still read as untested; it now says to repeat on the deployed build what the practice run already confirmed.
- No code changed, and nothing was installed.

### 2026-11-24: Deleted the play server

- You finished testing. With your OK, terminated `i-0b7a65293114c2785` and deleted security group `sg-0dc1226e85e0fc900`, key pair `undyne-play`, and the local key copy. A final check found nothing left except the terminated instance record, which AWS removes by itself: no volumes, snapshots, security groups, key pairs, or Elastic IPs.
- Next: the guided build. Still to answer: which steps you write yourself, and how much per session.

### 2026-11-24: Real iPhone test found an app-switching blocker

- Put the simultaneous practice version on a new temporary server (`i-0b7a65293114c2785`); the two-browser test passed through it over `wss://`.
- Your iPhone test: switching to Messages for 10 seconds after creating a room ended with "Lost connection to the server." This was the suspected iOS risk, now confirmed.
- You chose to hold the room and reconnect (about 50-70 lines estimated). Added to the practice copy: the relay holds a waiting room for 60 seconds, accepts "rejoin <code>", replies "waiting" to a joiner who arrives while the creator is away, and pings every 5 seconds; the game reconnects by itself, retrying for up to 10 seconds. Five new relay tests (12 total) and a browser test that cuts the creator's connection all pass, with no desktop warnings.
- Not yet tried on the iPhone, and not yet on the server.

### 2026-11-24: Laptop-created match worked; fix put on the server

- You played a match with the laptop creating the room and the iPhone joining, and found it works well. You noticed that attacks aimed at your own heart make the partner look like they go elsewhere, and accepted that.
- Put the reconnect fix on the play server; the two-browser test, including the dropped connection, passed through it.

### 2026-11-24: Room survived the app switch, but the iPhone had no sound

- Your retry: creating the room on the iPhone and switching to Messages no longer said "Lost connection", but then there was no sound on the iPhone, with silent mode off.
- SDL's web audio (`SDL_emscriptenaudio.c`, SDL 2.30.9) only works around sound blocked when the game starts; nothing restarts it if iOS pauses it later. Added about 10 lines to `web_templates/shell.html` in the practice copy that restart paused sound on any touch, mouse press, or key press. The browser test now pauses the sound and checks a key press restarts it; all passed. Put it on the server. Not yet confirmed on the iPhone.

### 2026-11-24: Sound fix confirmed on the iPhone

- After switching apps, one tap on the game brought the sound back on your iPhone. The music starts from its beginning instead of mid-song, since it doesn't advance while paused; you found that acceptable.
- Real-device results so far: the match works on iPhone and laptop, the room survives switching apps, and sound works after a tap. The aimed attacks make the partner look like they go elsewhere, which you accepted.
- Known gaps: the joiner's lobby just says "Connecting..." while waiting for an away creator, and if the creator stays away over 60 seconds the message is "That room doesn't exist."

### 2026-11-24: Practice run of simultaneous play

- Decided the soul colors: creator red, joiner yellow (Justice), fixed on both screens; the partner's heart keeps its color in green mode; colors come from tinting a white heart sprite.
- Rebuilt the practice run in `~/undyne_sdl2_solution` for simultaneous play. The relay and lobby carried over unchanged; turn swapping and the live view were removed (backed up in `~/.undyne_dryrun_tools/turn_swap_backup`).
- Passed with Emscripten 3.1.74 (the deploy version): relay tests, CI scripts, a desktop build with no warnings, a short desktop solo run, and a two-browser Chromium test covering the lobby, both colors, waiting for both players, the same seed on both for attacks 0-4, both HPs, a disconnect mid-attack, the relay being off, and solo.
- Checked the screenshots by eye. Found and fixed one bug: the two HP labels overlapped once HP went negative.
- Known look: in green mode both hearts sit in the same spot, so your own green heart blends with the partner's see-through one (lime for the creator, olive-brown for the joiner).
- Not tested: a real phone, Safari, audio by ear, and how drift feels over a long match. 4.0.13 (local) wasn't rerun this time.

### 2026-11-12: Cleaned up AWS

- The play server had deleted itself on 2026-10-30 as scheduled. With your OK, deleted its leftover security group (`sg-0760a55104318613e`) and key pair (`undyne-play`), and the local copy of the key. A final check found no instances, volumes, snapshots, security groups, key pairs, or Elastic IPs left from it.
- The branch is now `online-multiplayer`, which you renamed. No code changed.
- Switched the multiplayer design from turn swapping to simultaneous play (see the Handoff). The earlier smoothness fix for the live view no longer matters, since the live view is going away.
- Stopped partway through the soul color questions because you ran out of usage.

### 2026-10-30: Played on a real iPhone and computer

- You played a match across your iPhone and computer through the temporary server, and it worked. The audio and app-switching checks haven't been reported yet.
- You noticed the waiting player's view looked like 25-30 FPS. Measured about 24-25 frames per second, because a 33 ms timer on a roughly 10 ms game loop fires every 40 ms.
- Changed the dry run's live view to 60 per second with a timer that keeps its average: measured about 53-55 frames per second in headless Chromium, and data use rose from about 45 to about 100 MB per hour of play. All tests passed. Uploaded for you to try.

### 2026-10-30: Finished the multiplayer dry run

- All 7 milestones were built and tested in `~/undyne_sdl2_solution`. This repo's code is unchanged.
- Passed on Emscripten 3.1.74 (the deploy version) and 4.0.13 (local): relay tests, CI scripts, a clean desktop build, a desktop solo run, and a two-browser match in Chromium.
- Online test: passed through a temporary EC2 instance with `wss://` and a free `sslip.io` hostname, no paid domain needed. It ran before the connection-timeout fix below, which didn't change the online path. The instance ran for about 3 minutes and was then terminated; a final check found no instances, volumes, or security groups left.
- Bugs that testing found and fixed: a player waited 135 seconds to learn a deleted server was off (now 10 seconds), and the turn label overlapped a touch button.
- Measured: about 12 KB/s while streaming (about 45 MB per hour of play), and a median of 48 ms from this machine through the relay and back.
- New code came to about 740 lines plus the lobby, more than the plan's estimate of roughly 470.
- Not tested: a real iPhone or Safari, audio by ear, how the delay feels, and the deployed GitHub Pages site. WebKit needs system libraries, so it was skipped to avoid global changes.
- Tooling note: keep Python environments out of the repo folder, because `scripts/check_pragma_once.py` scans every folder and fails on `.venv`.
- The AWS credentials on this machine belong to a user named `object-storage-bench`, which can create EC2 instances but can't read SSM parameters.

### 2026-10-30: Started multiplayer design

- Settled the multiplayer rules listed in the Handoff.
- Corrected an earlier mistake: Emscripten was already installed in `~/emsdk`, just not on the PATH.
- Added the "balance work against features" habit to `CLAUDE.md`.
- Chose an EC2 relay in Python, with hosting postponed until multiplayer works locally, and wrote the build plan.
- Baseline `make web` built with local Emscripten 4.0.13 in about 29 seconds.

### 2026-10-30: Reviewed old branches

- Decided to leave all old branches as they are, with nothing pushed. Deleting them is a possible far-future cleanup.
- `claude-refactor-big` was made for a refactor that's no longer the plan; you have a different task in mind, not yet described.

### 2026-10-30: Set up session handoff

- Added `CLAUDE.md` (session start, working habits, commands, layout), this file, and a Stop hook in `.claude/` that requires this file to be updated after files change.
- Decisions:
  - Docs only: no code or assets moved.
  - The habits apply to this repo only.
  - Clarifying questions are always asked, with no exceptions for now. You may dial this back later.
  - This file is tracked in git and keeps one growing log.
  - Claude runs read-only git commands only; you run anything that changes the repo.
- Tested the hook by piping sample input to it in a temporary folder; every path behaved correctly. It hasn't yet fired in a real session.
