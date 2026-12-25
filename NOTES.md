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
| 2 (701d7cf) | colour fonts remapped only when the palette changed. 2,217,088 bytes | see "On the badge" |
| release | `RELEASE=1` of build 1: 2,052,336 bytes; `strings` finds no "autorun" | not run |

## On the badge

(filled in after the first run)

## Open questions for the owner

- The films: try them (`robots-l.mvl` 5 MB for the briefings, the
  100 MB intro), or leave them out for good?
- 22 kHz sounds (5.2 MB of PSRAM) or 11 kHz (`-sound11k`, 2.6 MB)?
- Icon: the app still has Descent's icon.
- Should both Descent ports share one port layer (a submodule, or
  tanmatsu-port-kit), now that there are two?
- Descent 3 is "also installed": not looked at here (another engine, GPU).

## Lessons for the skill

- d2x builds from tanmatsu-descent's component by changing the source list (minus `d1x-rebirth/main/{custom,movie,snddecom}.cpp` and `similar/main/bmread.cpp`, plus `d2x-rebirth/main/{escort,gamepal,movie}.cpp`), `DXX_BUILD_DESCENT=2`, the include folder and `D2X_REBIRTH_HOME`: all seven configure-time patches of the sibling still find their text. Source: components/dxx/CMakeLists.txt (first commit). Badge: no (links). Belongs: scaffold.md.
- DXX-Rebirth cannot hold d1x and d2x in one binary without work upstream does not do: `DXX_BUILD_DESCENT` is a compile-time constant and each game is 1.1 MB of code and 8.9 MB of static data. A second game of such a tree is a second app. Source: SCOUT.md. Badge: no. Belongs: choosing.md.
- Descent II needs less texture RAM than Descent 1, not more: a 2.4 MB cache paged from one .pig per level set (`PIGGY_BUFFER_SIZE`, similar/main/piggy.cpp:173-179), where Descent 1 loads the whole .pig. Its sounds are the big part: descent2.s22 is 5.16 MB in RAM, `-sound11k` halves it. Source: SCOUT.md (malloc trace on the PC). Badge: no. Belongs: choosing.md.
- A host scout of an SDL 1.2 game under Xvfb: `SDL_VIDEODRIVER=x11` (without it sdl12-compat could not set a video mode), keys with xdotool, pictures with ImageMagick `import -window root`; the game ignores SIGTERM, so `kill -9` by pid, or old copies keep writing the same log. Heap and frames without a debugger (ptrace_scope 1 refuses gdb attach): an LD_PRELOAD library that counts `SDL_Flip`, prints `mallinfo2()` on SIGUSR1 and a backtrace for each allocation over 200 KB. Source: build/host/run/probe.c (not committed; copy in tools/host-probe.c). Badge: no. Belongs: diagnostics.md, "Test on the host first".
- Sub-agents of one coordinator session share the MCP server's session: `badge_status` marks another worker's claim "(yours)", so a `badge_claim` could take over a sibling worker's badge. Check that no claim is held before claiming. Source: badge_status output, 2026-12-25. Badge: yes. Belongs: shared-badge.md.
