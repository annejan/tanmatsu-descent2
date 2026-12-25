# Descent II for Tanmatsu: notes

The producer's notebook. Newest facts win over the README.

## The owner's answers

- 2026-12-25: "descent 2 and 3 are also installed", "let's go". The owner is
  not watching this session: no questions asked, open ones are below.
- No push, no GitHub repository, no tag, no store pull request: the owner's.
- tanmatsu-descent is a released port of another session: read only.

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
| release | `RELEASE=1` of build 1: 2,052,336 bytes; `strings` finds no "autorun" | not run |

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
gamepad, network play.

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

## Open questions for the owner

- Install for you to play? The app was deleted from AppFS after the tests.
  `make install DEVICE=tanmatsu` (debug build, 34 pages) or `make install-sd`
  puts it back; the data is on the card.
- 800x480 at 16 fps or 640x480 (4:3, bars left and right) at 20 fps as the
  default? Now 800x480, as Descent.
- The menus run at 8 to 12 fps. Not profiled yet.
- The films: try them (`robots-l.mvl` 5 MB for the briefings, the
  100 MB intro), or leave them out for good?
- 22 kHz sounds (5.2 MB of PSRAM) or 11 kHz (`-sound11k`, 2.6 MB)?
- Icon: the app still has Descent's icon.
- Should both Descent ports share one port layer (a submodule, or
  tanmatsu-port-kit), now that there are two?
- Descent 3 is "also installed": not looked at here (another engine, GPU).

## Lessons for the skill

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
