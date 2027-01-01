# Descent II for Tanmatsu: notes

The producer's notebook. Newest facts win over the README.

## The owner's answers

- 2026-12-25: "descent 2 and 3 are also installed", "let's go". The owner is
  not watching this session: no questions asked, open ones are below.
- No push, no GitHub repository, no tag, no store pull request: the owner's.
- tanmatsu-descent is a released port of another session: read only.

- 2026-12-25, on "800x480 at 16 fps or 640x480 at 20 fps": "Make resolution
  selectable/changeable .. we have done that before". Done in b695ab1: the
  player picks in Options, Graphics, Screen resolution.

- 2026-12-26, after playing (below): "default .. it was great". The default
  resolution stays 800x480.

## Playtest by the owner

2026-12-26, about 00:45, on the badge: the debug build of 25 December 18:24
(the code of 6dbbcaa), at the default 800x480. The owner's words:

> Descent II sounds, looks .. plays great with mouse and controller .. might
> have been some light blue flashes

and on the resolution: "default .. it was great".

Verified by a person with that: the picture on the panel, the sound, play
with a USB mouse and a USB controller, 800x480 as the default.

The light blue flashes: seen in a debug build. Its heartbeat asked for the
largest free block every two seconds, which walks the heap with interrupts
off; the same call made Descent 3's flashes. The release build has no
heartbeat. The owner played the store's 0.1.0 on 2026-12-28 and, asked about
the flashes, said "Yeah Descent2 was perfect". The debug build no longer makes
the call; it has not run on a badge since. The game also has blue flashes of
its own, on a weapon pickup (`PALETTE_FLASH_ADD(7,14,21)`) and on a force
field (`(0,0,60)`).

Not covered by this playtest, as far as the owner said: the badge's own
keyboard, Load, the films, levels past the ones played, the release binary,
the other resolutions on the panel, a change of mode during a level.

## Decisions

- **Own app, own repository** (`com.annejan.descent2`), made from
  tanmatsu-descent 0.1.1 (982d0bd). Why not a second engine inside the
  Descent app: SCOUT.md, "Own app or inside the Descent app".
- **Engine**: DXX-Rebirth 3155f19a3 (the same commit as tanmatsu-descent),
  d2x, unmodified submodule, the same seven configure-time patches. PhysicsFS
  3.2.0 and libADLMIDI 117a2d7 as there.
- **Port layer**: the sibling's own files (`components/dxx/port`), not yet
  tanmatsu-port-kit's components: the sibling's are proven with this engine,
  and the first run was the goal. Moving to the kit is open.
- **Data folder**: `/sd/descent2`. Settings, pilots, saves, `log.txt`,
  `stderr.txt` there too. `/sd/descent` is the sibling's: not touched.
- **Engine arguments**: `-nomovies` (films not tried yet). More in
  `/sd/descent2/d2x.ini`.
- **Video**: the panel's 800x480, 8-bit, palette step on the PPA, as the
  sibling. **Audio**: the engine's 22050 Hz 8-bit, resampled to 44100 Hz;
  music HMP on libADLMIDI, banks 2 to 6 (6 is `d2melod.bnk`).
- **Tasks**: game on core 0 with a 256 KB stack in PSRAM, audio and PPA
  present on core 1, as the sibling.
- **Memory**: the engine's 8.9 MB of static data in PSRAM (`linker.lf`).
- **Partition table**: one 3200K slot (the image is 2,216,816 bytes, 34
  pages; the template's 2048K slot is too small).
- **Unattended runs**: `port/autorun.c`, debug builds only. Trigger file
  `/sd/descent2/autorun.txt`; scripted keys go in through the SDL event
  shim; the script's clock runs only while the game polls input; a timer
  task leaves; a marker file sends a run after a crash back to the launcher.
- Tanmatsu only: no Konsool target. No flash targets in the Makefile.

## Badge protocol

- MCP server `tanmatsu`: `badge_claim` (holder `descent2-port`,
  `sd_folders: ["/sd/descent2"]`), `appfs_install`, `app_start`,
  `console_read`, `badgelink_mode`, `badge_release`.
- Three other port sessions share the badge (Cannon Fodder, Hexen II, RCT).
- This session's sub-agents share one MCP session: `badge_status` shows
  another worker's claim as "(yours)". The coordinator's rule: `badge_status`
  before every claim and every badge step; claim only on "claim: free";
  15 minutes at most; leave the badge in BadgeLink mode.
- The owner, through the coordinator: delete `com.annejan.descent2` from
  AppFS after each round of tests (AppFS is shared by six workers), and
  install again for the next. The files in `/sd/descent2` stay.

## Build list

| Build | What | Result |
|---|---|---|
| host | d2x with SCons on the PC | level 1 drawn; SCOUT.md |
| 1 (e387649) | first badge build: d2x sources, `/sd/descent2`, bank 6, autorun, 3200K slot. 2,216,816 bytes, 34 pages | On the badge: starts, title music plays (bank 6), menus at 1.3 fps (790 ms a frame), the scripted keys never came (their clock counts at most 100 ms a poll), left by itself after 80 s. No crash. |
| 2 (701d7cf) | colour fonts remapped only when the palette changed. 2,217,088 bytes | On the badge: menus 13.6 fps. Crash at New game: `Allocation of 5157249 bytes failed`, PSRAM 1.0 MB free, abort (uncaught bad_alloc). The next start reported the crash and went to the launcher by itself. |
| 3 (in 91934e3) | `PHYSFS_setBuffer` capped at 64 KB. 2,217,120 bytes | On the badge: **level 1 loaded and ran 35 s**, no crash; numbers below. 12 KB left of the 256 KB game stack. Played at 640x480: the first start without `descent.cfg` had fallen back from 1024x768 and saved that. |
| 4 (91934e3) | game stack 640 KB; first start at 800x480 (`game.cpp` copy); `shot` in autorun saves the panel's picture. 2,217,680 bytes | On the badge, two runs: level 1 at 800x480, 15.7 to 16.6 fps, pictures saved and looked at. No crash. |
| 6 and 7 (b695ab1) | resolution choice: list of five modes, custom values limited to the panel, mode switch allocates first. 2,217,792 bytes | On the badge, seven runs: each mode in the menu and in level 1, and one change of mode in the menu. Table in "Screen resolution". One of the seven runs ended with a fault inside the restart to the launcher (below). |
| release | `RELEASE=1` of build 1: 2,052,336 bytes; `strings` finds no "autorun" | not run |

## Screen resolution

The player picks the size of the game's picture in Options, Graphics, Screen
resolution: DXX-Rebirth's own menu. It lists what the SDL shim's
`SDL_ListModes()` gives, the shim scales each to the panel with the PPA, and
the choice is kept in `/sd/descent2/descent.cfg` (`ResolutionX`,
`ResolutionY`, `AspectX`, `AspectY`). The change is at once when the menu
closes (`apply_resolution()` calls `gr_set_mode()`): no restart.

The earlier ports that did this: tanmatsu-descent (the same shim and list,
never measured per mode), tanmatsu-duke3d (the game's own video mode menu fed
from the shim's list, and "a mode switch allocates first, frees last",
e571d6a), tanmatsu-lara (400x240 and 800x480 on F3). The skill's
display.md, "Resolution, aspect and scale", has the pattern: render small by
choice, whole-number scale where the engine takes any size (400x240).

Measured on the badge, build 7 (b695ab1), debug build, level 1 of the first
mission from the start to about 35 s of flying and shooting by script; one
run of 90 s per mode. "Lowest" is the lowest free PSRAM of the whole run (the
level load).

| Mode | On the panel | Scale | Menu (pilot list) | Level 1 | Game, a frame | Conversion | PSRAM free in the level | Lowest |
|---|---|---|---|---|---|---|---|---|
| 800x480 (default) | 800x480, full | 1.0 | 7.5 to 10.8 fps | 15.3 to 16.2 fps | 54 to 57 ms | 7.9 ms | 9.48 MB | 3.48 MB |
| 640x480 | 640x480, bars left and right | 1.0 | 8.1 to 11.1 fps | 19.8 to 21.5 fps | 40 to 44 ms | 6.4 ms | 9.82 MB | 3.86 MB |
| 400x240 | 800x480, full | 2.0 | 34 to 38 fps | 38.6 to 42.7 fps | 17 to 21 ms | 2.6 to 3.2 ms | 11.10 MB | 5.35 MB |
| 320x240 | 640x480, bars left and right | 2.0 | 36 to 39 fps | 42.3 to 45.8 fps | 14 to 18 ms | 2.2 ms | 11.19 MB | 5.44 MB |
| 320x200 | 760x475 | 2.375 | 37 to 43 fps | 43.6 to 46.0 fps | 12 to 15 ms | 1.8 ms | 11.25 MB | 5.51 MB |
| 640x400 (custom values only) | 760x475 | 1.1875 | 21 to 26 fps | 21.1 to 23.3 fps | 37 to 42 ms | 5.5 ms | 10.29 MB | 4.55 MB |

- From 400x240 down the frame rate ends at about 46 fps: the rest of each
  frame is "waiting for the panel" (2 to 8 ms).
- The game has two sets of fonts and menu art: large from 640x480 up
  (`HIRESMODE`), small below, and it does not scale them. At 400x240,
  320x240 and 320x200 the small set is doubled or more by the PPA, the size
  of the 1996 game. At 640x400 the small set is shown at 1.19 times: hard to
  read, so 640x400 is not in the list. "Use custom values" still takes it,
  and any other size from 320x200 to 800x480; a larger one gets the game's
  warning box and the old mode stays.
- The menus are much faster below 640x480 (34 fps and more, against 8 to
  11): the large menu art and fonts are the slow part.
- The briefing before a level always sets 640x480 and the level sets the
  chosen mode back (seen in every run, also at 800x480). So each run has two
  mode switches; none failed.
- Change in the menu, by script: from 800x480, Options, Graphics, Screen
  resolution, 400x240 chosen, Esc. The log has "Picture 400x240 at 2.0000x"
  2.5 s after the picture of the list, the menu went on at 400x240, a new
  game loaded and ran at 42 fps, and `descent.cfg` on the card had
  `ResolutionX=400`, `ResolutionY=240`, `AspectX=3`, `AspectY=5` after the
  run. Pictures: build/modes/switch-1-list.png, switch-2-after.png.
- Pictures of each mode (menu and level, saved before the scale step):
  build/modes/*.png. Looked at: menu and level complete in each, HUD text
  (shield, energy, score, weapons) in place, right colours.
- The default stays 800x480. 400x240 is the candidate for a better first
  impression: 2.6 times the frame rate (41 against 16 fps), the full panel,
  a whole-number scale. Against it: a quarter of the pixels and the small
  fonts and art. The owner played at 800x480 and called it great
  (2026-12-26): the default stays. Nobody has looked at 400x240 on the
  panel.
- PC: not usable for the low modes. The host build's sdl12-compat writes
  past its own texture in `SDL_UpdateRects()` when the briefing changes from
  320x200 or 400x240 to 640x480 (valgrind: invalid write in
  SDL12_compat.c:7541, block from `SetVideoModeImpl`), and glibc aborts.
  Valgrind showed no error in the game's code up to there. 800x480 and
  1024x768 ran on the PC before (SCOUT.md). The badge's own shim has no such
  fault.
- Not tried: the "Fullscreen" box in that menu, a custom value, a change of
  mode during a level (F2), the cockpit views (F3) at the low modes, the map.

### A fault inside the restart to the launcher (once, not seen again)

The 320x240 run printed "AUTORUN done" and the next start reported: 'Store
access fault' on core 1 in task 'autorun', MEPC 0x4ff182da
(`Cache_WriteBack_All`, esp_rom_cache_writeback_esp32p4.c:65, the first
write to a cache register), RA `esp_restart_noos_inner`, MTVAL 0x3ff1009c
(`CACHE_SYNC_MAP_REG`), called from `dxx_tanmatsu_quit()` in the script's
timer task. The badge came back to the launcher all the same; the next start
only showed the crash report and did not run its script.

`esp_restart_noos()` resets and stalls the other core where it stands and
then writes the cache's registers. The game task on that core spends part of
each frame in a PPA call (palette conversion) with a cache write-back
inside, and the present task does the same on core 1. The guess: the reset
came in the middle of such an operation. Not proven.

**Not reproduced** (the test round, below): 30 restarts the old way gave no
fault. **The fix is in all the same** (370d1ce): `dxx_tanmatsu_quit()` stops
the game task when another task asks for the restart, takes the present
task's token so that no picture is in work, waits 30 ms and restarts. 20
restarts with it gave no fault and no hang, and so did a Quit from the menu.
With a fault seen once in 37 old-way restarts, 20 clean ones do not show
that the fix works: only that it does no harm.

## The test round of 2026-12-25, evening (nobody at the badge)

Builds: debug 370d1ce plus the test aids of the commit after it; the release
build with the test script (`RELEASE=1 RELEASE_TEST=1`, 2,056,864 bytes).

| Test | Result | Evidence |
|---|---|---|
| Restart fault, reproduce: 20 restarts the old way from the 320x240 menu, 10 from inside level 1 (flying) | **not reproduced**: 0 faults in 30 | build/round3/exitloop-old.txt, exitloop-old-level.txt |
| Restart with the fix: 20 restarts from the 320x240 menu | passed: 0 faults, no hang | build/round3/exitloop-new.txt |
| Quit from the main menu by scripted keys | passed: "Descent II returned 0", "Quitting to the launcher", launcher back | console |
| A start after that Quit | passed: clean start, no crash report | console |
| Fresh settings (`descent.cfg` deleted before the start) | passed: "Picture 800x480", level 1 at 16 fps, the new `descent.cfg` has 800x480, aspect 5:3 | console, build/round3/fresh-descent.cfg |
| Custom value 1024x768 in the resolution menu | passed: the game's warning box "Entered resolution must be 320x200 to 800x480", "Revert to 800x480"; no mode change, `descent.cfg` still 800x480 | build/round3/box-2.png, box-3.png |
| Release build, level 1 at 800x480 | passed: 15.3 to 16.7 fps, PSRAM 9.3 MB free in the level (lowest 3.54 MB) | build/round3/release-800x480.txt |
| Release build, level 1 at 400x240 | passed: 40.6 to 42.9 fps, PSRAM 10.9 MB free (lowest 5.41 MB) | build/round3/release-400x240.txt |
| Soak: 9.5 minutes in level 1 at 800x480, scripted flying and firing (score 1300, shield 100 to 42) | passed: no crash, no failed allocation | build/round3/soak-log.txt |
| Save in the level (Alt+F2, Enter, Enter) | passed: the Save game list on the picture, `player.sg0` on the card | build/round3/soak-3.png |
| Load (Alt+F3) | **not shown**: the picture after it has less shield than at the save | build/round3/soak-6.png |

Soak numbers (debug build): frame rate 10.6 to 20.4 fps in windows of 5 s,
about 15 on average, the same in the first and the last minutes. Free PSRAM
9.464 MB at 70 s, 9.465 MB at 560 s: flat, no leak (lowest of the run
3.48 MB, at the level load). Game stack: 405 KB of 640 KB left through the
flight, 373 KB after the save and load keys. Internal RAM 45 KB free
throughout.

The release build is as fast as the debug build: the log costs nothing that
shows.

Still unverified after this round and the owner's playtest of 2026-12-26
(which verified picture, sound, USB mouse and USB controller): the badge's
own keyboard by hand, Load, the films, other texture sets (the script ran
only level 1), the real release binary run on the badge (the measured one is
the same code plus the script), a change of mode during a level, the cause
of the restart fault.

Left on the card by the tests: `player.sg0` (the save of the test pilot
"player").

## On the badge

All numbers from unattended runs (`autorun.txt`: Enter for the pilot, New
game, level 1, difficulty; Esc for the briefing; then W, left, fire, W,
right, space, S). Nobody watched and nobody played. The camera's picture was
black in the one try (15:02, a dark room or a closed lid).

Build 3, 2026-12-25, level 1 ("on the badge"):

| What | Number |
|---|---|
| Frame rate in level 1 at 640x480 | 20.0 to 21.5 fps over 5 s blocks |
| One frame | 46.6 to 50.0 ms: 40.2 to 43.6 game, 6.4 colour conversion (PPA), 0.0 waiting for the panel |
| Main menu at 640x480 | 10.9 fps (91.6 ms a frame, 85.4 in the game task); 13.6 fps in build 2 with whole-file buffers |
| Briefing | 20.1 fps |
| Level load (New game to first frame in the level) | about 8 s (keys at 48.6 s, music of the level at 56.4 s) |
| PSRAM free at start of the app | 20.9 MB |
| PSRAM free in the main menu | 9.26 MB (3.36 MB in builds 1 and 2) |
| PSRAM free in level 1 | 10.2 MB (largest block 5.9 MB) |
| PSRAM lowest during the run | 4.26 MB (when the mission loads the sounds a second time) |
| Internal RAM free | 45 KB (largest 43 KB), as the sibling |
| Game stack | 244 KB used of 256 KB at the level load |
| OPL3 music | 3 to 10% of core 1 |
| Sound | opened at 22050 Hz, 8 bit, stereo; `descent.hmp` then `game01.hmp` play with bank 6. Not heard by anyone, not recorded. |
| Exit | the timed leave reaches the launcher (the path of the power button and of Quit); Quit in the menu itself not tried |

Build 4, 2026-12-25, level 1 at 800x480 ("on the badge"), `descent.cfg`
set to 800x480 by hand for this run (the first-start default is in the
build but was not tried on an empty folder):

| What | Number |
|---|---|
| Frame rate in level 1 at 800x480 | 15.7 to 16.6 fps over 5 s blocks while flying, turning and firing. The first run of build 4 never reached the level (one Enter short); its 17.4 fps blocks are the main menu with nothing over it |
| One frame | 60.3 to 63.6 ms: 52.3 to 55.7 game, 7.9 colour conversion, 0.0 waiting for the panel |
| Main menu at 800x480 | 7.6 to 12.3 fps (81 to 132 ms a frame) |
| PSRAM free in level 1 | 9.5 MB (largest block 5.9 MB); lowest in the run 3.48 MB |
| Game stack | 250 KB used of 640 KB |
| Pictures | `shot` wrote the frame that was on the panel: the main menu, the difficulty menu, and level 1 twice (start; after flying: shield 75, energy 98, concussion 5, another place). Colours and layout right. In `build/run4-shot*.png`, `build/run5-shot*.png` (not committed: game graphics). |
| Sound | microphone, 20 s from the start of the app: -58 dBFS for 14 s, then -46 dBFS with 1.7 to 2.3 kHz strongest for the last 6 s. A level that rose by 12 dB, not a proof of the tune. |
| Keys | the scripted keys go in through the SDL event shim, as real keys do after the scancode table: Enter, Esc, W, S, left, right, Ctrl, space all acted. The keyboard itself: not pressed by anyone. |

640x480 against 800x480: 20 to 21.5 fps against 15.7 to 16.6. The game
task's part grows with the pixels (41 to 54 ms).

Not tried on the badge: the release build, a start on an empty folder with
build 4, Quit from the menu, saved games, levels past the start of level 1,
the other five texture sets, the films, the guide-bot, USB mouse and
gamepad, network play. (Later: the test round of 25 December and the owner's
playtest covered several of these; see those sections.)

What build 1 and 2 taught, both on the badge:

- 1.3 fps in the menus: `gr_palette_load()` of the SDL 1.2 backend reads
  every colour font from the HOG again, and the menus call it every frame.
- Out of PSRAM at New game: `PHYSFSX_openReadBuffered()` gives each file a
  buffer of the file's size.
- A fresh folder fell back to 640x480 and saved it: without `descent.cfg`
  the patched default never reaches `Game_screen_mode`. tanmatsu-descent
  has the same code path (not checked on the badge there).

On the card now: `/sd/descent2` with descent2.hog, descent2.ham,
descent2.s11, descent2.s22 and all six .pig files (46.4 MB), a pilot
"player", `descent.cfg` at 800x480. The app is not in AppFS (deleted after
the tests, the owner's rule for today).

## Release 0.1.0 (2026-12-26)

- Authority: the owner's words "tiem for a release to app repo", relayed
  by the coordinator session.
- The release build (ae7fe9a, 2,053,344 bytes, 32 AppFS pages, `strings`
  finds no "autorun" or "exitloop") was installed over the debug build at
  01:10 and started. The owner was at the badge, saw it start ("descent 2
  started") and quit it by hand ("I quit the game"): on the badge, by a
  person. Nobody played a level with this build yet.
- The camera showed only black (dark room) and a release build has no
  console, so the session could not see the menu itself. Not knowing of
  the owner's Quit, it ran `badge_recover` with `rom_reset`: both cores
  were in ROM code (cpu0 pc 0x4fc00f36, cpu1 pc 0x4fc00b18). The owner
  said after: "it came back", the launcher by itself. So a Quit of the
  release build by a person reached the launcher, and the silent console
  was the launcher, not the exit fault. The `rom_reset` was not needed.
- New in this build and not tested on the badge: after a panic or a
  watchdog reset the release build goes to the launcher instead of
  starting the game again (`crashlog.h`, the reset reason).
- Published: https://github.com/annejan/tanmatsu-descent2, tag `v0.1.0` on
  0c0ae93, release with `descent2-tanmatsu.bin` from GitHub Actions
  (2,053,280 bytes, SHA-256 06478ca6...e5a9ef7c). That CI binary did not run
  on the badge; the local build of the same commit did. Store: pull request
  367 to Nicolai-Electronics/app-repository, branch `add-descent2-0.1.0`.
- Icons: drawn by `tools/mkicon.py` (a wire tunnel and the numeral II),
  CC0-1.0, no game artwork.

## Open questions for the owner

- Install for you to play? The app was deleted from AppFS after the tests.
  `make install DEVICE=tanmatsu` (debug build, 34 pages) or `make install-sd`
  puts it back; the data is on the card.
- Default resolution: closed. 800x480 stays ("default .. it was great",
  2026-12-26). 400x240 at 41 fps is a choice in the menu.
- The fault inside the restart to the launcher was seen once and not again
  in 30 tries; a fix on a guess is in. Enough for a release?
- The menus run at 8 to 12 fps. Not profiled yet.
- The films: try them (`robots-l.mvl` 5 MB for the briefings, the
  100 MB intro), or leave them out for good?
- 22 kHz sounds (5.2 MB of PSRAM) or 11 kHz (`-sound11k`, 2.6 MB)?
- Icon: the app still has Descent's icon.
- Should both Descent ports share one port layer (a submodule, or
  tanmatsu-port-kit), now that there are two?
- Descent 3 is "also installed": not looked at here (another engine, GPU).

## Release 0.1.1 (2026-12-28)

Measured with a RELEASE_TEST build and a script of gamepad buttons (new game,
save, load, save again), 112 s: 6727 refreshes, 0 late, the longest 16.7 ms.
tanmatsu-descent 0.1.3, same changes: 6146 refreshes in 102 s, 0 late. The
same Descent 1 test before the change of the cache setting had 25 late of
4319. Quit by gamepad was reached in Descent 1's run, not in Descent II's.

## Release 0.1.2 (2026-12-31)

The same changes as tanmatsu-descent 0.1.4. On the badge, 2026-12-31, test build of 9ce4a4a, two scripts of 84 s, one with a simulated gamepad and one with the keys: volume 70 as in the launcher, 14 quick taps sent and all counted, 18 of 18 pictures right, 0 late refreshes, internal RAM 283 KB free after the game, PSRAM 3.5 MB free at least.

- **The volume.** Neither game ever saved one: the volume keys count until the
  game ends. So there is no old default to move, and the start takes the
  launcher's (`port/tpk_audio_launcher.c`, one file of tanmatsu-port-kit 0.4.0;
  the ports do not use the kit). One percent is about 0.9 dB: at 70 the game is
  about 27 dB softer than 0.1.1, which started at 100.
- **How loud the game is by itself** (on a PC, at full volume, the game's own
  sliders at their default 8): the music at -24 to -32 dBFS RMS over 90 s, with
  peaks at -4 to -17; the effects at -15 to -16 in seconds of steady firing, with
  peaks at -2.5. Descent 1: music -24 to -29, firing -11 to -16, peaks at 0.
  Not measured on the badge.
- **What was lost.** Keys, mouse clicks and a gamepad's buttons were kept, but
  the d-pad and the left stick were read as they stood at each picture, and two
  taps of one button between two pictures counted as one. Now badge_hid keeps
  the last 16 changes and `pump_pad()` gives one a call. `event_flush()` had to
  change for that: it stopped at the first look with fewer than 128 events.
- **Older presses.** A press that waited more than half a second (a load) may
  only let go of what is down. A press that opens a page leaves the rest to that
  page's own `event_flush()`.
- **No stall detector.** `crashlog_watch()` is in the code, but nothing calls it,
  and a release does not have it. A hang with working interrupts stays until the
  badge is switched off. The interrupt watchdog (300 ms) restarts the badge, and
  this app then goes to the launcher. tanmatsu-descent's release has no such
  check of the reset reason: it starts again.
- `test/run.sh` runs the port's own USB and event code on a PC. The code of
  0.1.1 fails 9 of its 16 checks. Both games also ran on a PC with the real
  menus behind that code: quick taps, a new game, save, load and Quit, once with
  the gamepad alone and once with the keys alone.

## Release 0.1.3 (2027-01-01)

- One repair, no new features: `CONFIG_FATFS_ALLOC_PREFER_EXTRAM=y`. FatFs takes
  a sector buffer of 512 bytes for each open file; with the main internal RAM
  full it came out of the SPM, where the card's transfer is refused (0x106). Found
  and proved in tanmatsu-jazz2 0.1.1.
- A test script has a new step, `<ms> cardtest` (`port/cardtest.c`, debug build
  only): it fills the internal RAM on purpose and writes and reads three files.
  The log says PASS, FAIL or SHOWS NOTHING, with the buffer's address.
- Still no stall detector and no crash record in the release build.

On the badge, 2027-01-01, by script (test build of ec22e97): 16 of 16 pictures of the game right and the briefing there, level 1 at 10.5 to 15.1 pictures a second, 45 KB of internal RAM free, no 0x106, out by Quit. Both `cardtest` steps say SHOWS NOTHING: the SPM was taken. The release build drew at 45 s. The script found the player's own pilot, because `-hogdir` is in the search path; it wrote only to its own folder.

## Lessons for the skill

- `esp_cache_msync()` C2M over a whole picture holds the interrupts off in one critical section (about 1 ms); below chip revision 3 the panel's DMA is restarted from an interrupt at each refresh, and a late one is a light blue blink. `CONFIG_ESP_MM_CACHE_MSYNC_C2M_CHUNKED_OPS=y` with `..._MAX_LEN=0x4000` took Descent 1 from 25 late of 4319 refreshes to 0 of 6146. It did not help in tanmatsu-fallout (its NOTES.md, builds 10 and 11). Source: sdkconfigs/general, components/dxx/port/refresh_watch.c.
- DXX-Rebirth's save picture was broken: `state_save_all_sub()` calls `render_frame(*cnv, ...)`, but the texture mapper draws in `grd_curcanv`. Set the current canvas around that call. The list of saves then scaled the picture for 640x480 only. Saves made before keep the broken picture. Source: components/dxx/CMakeLists.txt (state.cpp).
- A menu row that leads to a part the port does not have is a crash that waits: the port starts no lwIP, and a socket opened from Multiplayer reaches `abort()` in `tcpip_send_msg_wait_sem` (read in the code, not seen on the badge). Take the row out. Source: components/dxx/CMakeLists.txt (menu.cpp).
- A test script one button short walked into another menu, and the run without a result looked like a crash in save and load. Run the script on a PC build first, and look at a picture before each step that matters. Source: this file, Release 0.1.1.
- DXX-Rebirth's SDL 1.2 `gr_palette_load()` ends with `gr_remap_color_fonts()`, which reads every colour font from the HOG again; the menus call it each frame. With Descent II's high-resolution fonts: 790 ms a frame, 1.3 fps. Remap only when `gr_palette` or the font objects changed: 13.6 fps. Source: components/dxx/port/fonts_tanmatsu.cpp, CMakeLists.txt (701d7cf). Badge: yes. Belongs: symptoms/6-slow.md.
- `PHYSFSX_openReadBuffered()` (DXX-Rebirth common/misc/physfsx.cpp:46-49) sets a PhysicsFS buffer of the whole file's size, halving only when malloc fails. Descent II keeps its 4.9 MB .pig open and reads a 5.2 MB sound file: 3.4 MB of PSRAM free in the menu and `bad_alloc` at New game. `-Wl,--wrap=PHYSFS_setBuffer` with a 64 KB cap: 9.3 MB free in the menu, 9.5 to 10.2 MB in a level. tanmatsu-descent has the same buffers. Source: components/dxx/port/dxx_tanmatsu.cpp (91934e3). Badge: yes. Belongs: storage-memory.md.
- Rebirth without a `descent.cfg` returns from `ReadConfigFile()` before it copies the default resolution to `Game_screen_mode` (1024x768 in game.cpp): the SDL shim refuses that, the game falls back to 640x480 and saves it. A patch of the default in config.cpp alone never shows on a fresh card; tanmatsu-descent has only that patch. Source: components/dxx/CMakeLists.txt, the game.cpp copy (91934e3); run 1 stderr.txt "Cannot set 1024x768". Badge: yes (the fallback); the fix was not run on an empty folder. Belongs: symptoms/5-picture.md.
- Descent II's level load used 244 KB of a 256 KB PSRAM stack that was enough for Descent 1 (12 KB left, seen only because the heartbeat logs the high-water mark). Log the stack mark in the heartbeat of every port and read it after the first level. Source: run 3 log, dxx_tanmatsu.cpp (91934e3). Badge: yes. Belongs: diagnostics.md.
- An unattended script whose clock counts at most 100 ms per input poll stands still in a slow screen: at 1.3 fps a 14 s wait took over 100 s and the run ended before the first key. Good against long loads, so keep it, but look at the frame rate before blaming the script. Source: components/dxx/port/autorun.c; run 1 log. Badge: yes. Belongs: tanmatsu unattended.md.
- With the camera dark, a `shot` step in the trigger file that writes the RGB565 picture before the PPA's scale step (after `esp_cache_msync` M2C: the PPA wrote it) showed menu and level with right colours; 768 KB a picture, 11 s to download. Source: components/dxx/port/sdl12_video.c `sdl12_video_dump()`, tools/shot2png.py (91934e3). Badge: yes. Belongs: tanmatsu unattended.md.
- Polling `badge_status` every 2 minutes loses the badge to a worker that claims again within seconds of its own release: three turns of another worker passed before a broker gave an order. With several workers, ask the coordinator for an order early. Source: this session, 14:15 to 15:20. Badge: yes. Belongs: shared-badge.md.
- d2x builds from tanmatsu-descent's component by changing the source list (minus `d1x-rebirth/main/{custom,movie,snddecom}.cpp` and `similar/main/bmread.cpp`, plus `d2x-rebirth/main/{escort,gamepal,movie}.cpp`), `DXX_BUILD_DESCENT=2`, the include folder and `D2X_REBIRTH_HOME`: all seven configure-time patches of the sibling still find their text. Source: components/dxx/CMakeLists.txt (first commit). Badge: no (links). Belongs: scaffold.md.
- DXX-Rebirth cannot hold d1x and d2x in one binary without work upstream does not do: `DXX_BUILD_DESCENT` is a compile-time constant and each game is 1.1 MB of code and 8.9 MB of static data. A second game of such a tree is a second app. Source: SCOUT.md. Badge: no. Belongs: choosing.md.
- Descent II needs less texture RAM than Descent 1, not more: a 2.4 MB cache paged from one .pig per level set (`PIGGY_BUFFER_SIZE`, similar/main/piggy.cpp:173-179), where Descent 1 loads the whole .pig. Its sounds are the big part: descent2.s22 is 5.16 MB in RAM, `-sound11k` halves it. Source: SCOUT.md (malloc trace on the PC). Badge: no. Belongs: choosing.md.
- A host scout of an SDL 1.2 game under Xvfb: `SDL_VIDEODRIVER=x11` (without it sdl12-compat could not set a video mode), keys with xdotool, pictures with ImageMagick `import -window root`; the game ignores SIGTERM, so `kill -9` by pid, or old copies keep writing the same log. Heap and frames without a debugger (ptrace_scope 1 refuses gdb attach): an LD_PRELOAD library that counts `SDL_Flip`, prints `mallinfo2()` on SIGUSR1 and a backtrace for each allocation over 200 KB. Source: build/host/run/probe.c (not committed; copy in tools/host-probe.c). Badge: no. Belongs: diagnostics.md, "Test on the host first".
- Sub-agents of one coordinator session share the MCP server's session: `badge_status` marks another worker's claim "(yours)", so a `badge_claim` could take over a sibling worker's badge. Check that no claim is held before claiming. Source: badge_status output, 2026-12-25. Badge: yes. Belongs: shared-badge.md.
- DXX-Rebirth's SDL 1.2 "Screen resolution" menu is fed by `SDL_ListModes()` and applies at once, so a resolution choice needs no menu work: curate the shim's list. Per mode on the badge, Descent II level 1: 800x480 16 fps, 640x480 20 fps, 400x240 41 fps, 320x240 and 320x200 45 fps (the panel's wait is the limit from about 46 fps). List only modes whose text is readable: the game has large fonts from 640x480 up, small ones below, and does not scale them, so 640x400 shows the small set at 1.19 times. Source: components/dxx/port/sdl12_video.c `SDL_ListModes()` (b695ab1); NOTES.md "Screen resolution". Badge: yes. Belongs: display.md, "Resolution, aspect and scale" (a row for tanmatsu-descent2 in the table; tanmatsu-descent has the same list unmeasured).
- Rebirth's "Use custom values" field takes any size from 320x200 up; one the shim refuses makes `gr_set_mode()` fall back to 640x480 and save that, without a message. Two text replacements in menu.cpp put the panel's size in the game's own check and warning box. Source: components/dxx/CMakeLists.txt, menu.cpp copy (b695ab1). Badge: no (built, the box was not opened in a run). Belongs: symptoms/5-picture.md.
- Descent II's briefing sets 640x480 by itself and the level sets the chosen mode back: every new game is two mode switches, so the shim's `SDL_SetVideoMode()` must take a switch at any time (new pictures first, old ones freed last). Source: run logs "Picture 640x480" in each of seven runs; sdl12_video.c (b695ab1). Badge: yes. Belongs: display.md, "A mode switch allocates first, frees last".
- sdl12-compat on the PC overruns its own texture when an SDL 1.2 game changes from a small mode to a larger one in a window (valgrind: invalid write in `SDL_UpdateRects`, SDL12_compat.c:7541), and glibc aborts with "corrupted double-linked list": it looks like a bug of the game. Run valgrind before reading the game's code, and test low modes on the badge. Source: build/host/run/vg.log (not committed). Badge: no. Belongs: diagnostics.md, "Test on the host first".
- `bsp_device_restart_to_launcher()` called from a helper task on core 1 while the game task still draws: once in seven runs a 'Store access fault' in `Cache_WriteBack_All` under `esp_restart_noos_inner` (MTVAL 0x3ff1009c). The badge reached the launcher, but the next start of the app spent itself on the crash report and skipped its trigger script. Cause not found. Source: build/modes/320x200-log.txt first version, NOTES.md "A fault inside the restart". Badge: yes. Belongs: tanmatsu unattended.md (and exit.md if it shows in a normal quit).
- `esp_restart()` without `bsp_device_restart_to_launcher()` starts the same app again (the launcher's choice of app in the RTC memory stays): a file with a count on the card gives a row of unattended starts and exits in one `app_start`, 16 s each, and each start writes how the exit before it went (the crash record). 50 restarts took 15 minutes of badge time and 6 tool calls. Source: components/dxx/port/autorun.c `autorun_exit_loop()` (370d1ce). Badge: yes. Belongs: tanmatsu unattended.md.
- A fault seen once in 7 runs was not seen in 30 tries made to reproduce it (20 from the menu, 10 from inside a level). Say "not reproduced", keep the fix that the code reading points to, and do not report clean runs with the fix as proof. Source: NOTES.md "A fault inside the restart". Badge: yes. Belongs: playtest.md (unattended runs, what a clean run shows).
- A release build has no console and no log, so an unattended run of it shows nothing. A third build variant (`RELEASE=1 RELEASE_TEST=1`: the release sdkconfig and `DXX_RELEASE`, plus only the trigger script) that writes frame rates in windows of 5 s and the heap to a file on the card gave the release's numbers: the same as the debug build (16 fps at 800x480, 42 at 400x240). `strings` on the real release still finds no "autorun". Source: Makefile, components/dxx/port/autorun.h `DXX_AUTORUN`, autorun.c `autorun_frame()`. Badge: yes. Belongs: tanmatsu unattended.md, release.md.
- A Quit from the game's own menu before the script's time is up left the run's marker file, and the next start went back to the launcher as "the run before did not finish". Remove the marker in the quit function. Source: dxx_tanmatsu.cpp `dxx_tanmatsu_quit()`, autorun.c `autorun_end()`. Badge: yes (the start after the Quit ran). Belongs: tanmatsu unattended.md.
- `badge_status` once gave no answer for 1800 s (the MCP call's limit) while another worker held the badge: half an hour of a turn lost. Do not put it in the same message as a step that must not wait. Source: this session, about 17:15. Badge: yes. Belongs: shared-badge.md.
- The same three faults were in the released tanmatsu-descent 0.1.1, measured on the badge at 800x480 with the owner's installed game: (1) whole-file PhysicsFS buffers: PSRAM free 8.61 MB in the menu and 8.54 MB in level 1; with the 64 KB cap 14.50 and 14.43 MB (5.9 MB more). (2) the colour fonts read again each frame: menus at 4 to 6 fps (150 to 300 ms of game time a frame); with the check 18 to 23 fps. (3) the game stack: 15.7 KB left of 256 KB after the load of level 1; 278 KB left of 512 KB. A fault found in a port made from a sibling is a fault to look for in the sibling. Source: tanmatsu-descent branch fixes-0.1.2 (0b7d2a7), build/test/*-log.txt there. Badge: yes. Belongs: other-ports.md (tanmatsu-descent), storage-memory.md, symptoms/6-slow.md.
- A test of an installed game with the owner's own files in its folder: copy `descent.cfg` and the pilot files aside with `fs_download` first, keep the script's trigger, result and pictures in another folder (`make build AUTORUN_DIR=/sd/<own folder>`), compare checksums after, put back what changed. Here nothing changed: the pilot files had the same md5 after three runs. Source: tanmatsu-descent 5a8fcb3, build/test/owner-*. Badge: yes. Belongs: tanmatsu unattended.md, shared-badge.md.
- **A release build has no console and the camera needs light: have a way to see that it started.** The release check of Descent II 0.1.0 had only the microphone and the owner's word. A marker file written at the menu, or a light on in the room, would do. Source: NOTES.md "Release 0.1.0". Badge: yes. Belongs in: port-game `references/release.md`, "Run the release build itself on the badge".
- **Ask the broker whether a person is at the badge before `badge_recover`.** The owner quit the app by hand during the session's own claim; the session read a silent console as a hang. Source: NOTES.md "Release 0.1.0". Badge: yes. Belongs in: port-game `references/shared-badge.md`.
