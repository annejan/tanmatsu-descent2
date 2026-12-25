# Scout: Descent II on the Tanmatsu

2026-12-25. Verdict: **go**.

Descent II (Parallax, 1996) with DXX-Rebirth's d2x, software renderer, on
the same port layer as tanmatsu-descent (Descent, d1x). Game data: the
owner's Steam install, copied to `gamedata/` (git-ignored). No demo data was
used and nothing was downloaded but source code (the three submodules,
SCons for the host build).

## What was done on the PC

- d2x built on the host with upstream's SCons, from a copy of the submodule
  in `build/host/src` (`d2x=1 opengl=0 sdl2=0 sdlmixer=0 sdlimage=0 lto=0
  use_tracker=0 editor=0 adlmidi=none screenshot=none`, GCC 16, `-O2 -g`,
  one core), against sdl12-compat and a PhysicsFS built from the submodule.
  One change was needed, the same one the Descent port makes: the `const`
  in `gr_palette_load()` of `similar/arch/sdl/gr.cpp`.
- Run under Xvfb with `-nomovies -window`, keys sent with xdotool: pilot
  name, New game, level 1, difficulty, Esc for the briefing. **Level 1
  loaded and drawn** at 800x480 and at 1024x768 (screenshots looked at, not
  kept). The menus had no background pictures in this host build
  (`sdlimage=0` turns PCX off); the badge build reads PCX itself.
- d1x built the same way, for the sizes only. Descent 1 data is not on this
  machine, so d1x was not run.

## What differs from Descent 1

| | Descent (d1x) | Descent II (d2x) | Where measured |
|---|---|---|---|
| Engine code, host `size` text | 1,389,839 | 1,588,367 (+14%) | PC only |
| Engine static data (bss), host | 8,573,256 | 8,974,248 | PC only |
| Engine static data, riscv32 | not built here | 8,880,524 (`.ext_ram.bss`) | badge build, linked |
| App image | 0x1f6200 (2,056,704; skill note) | 2,216,816 | badge build, linked |
| Sound data in RAM | all of descent.pig's sounds | descent2.s22: 5,157,249 bytes (22 kHz), or descent2.s11: 2,602,492 with `-sound11k` | PC only (malloc trace) |
| Textures in RAM | the whole descent.pig | a 2,457,600-byte cache, filled from one .pig per level set | PC only (malloc trace) |
| Heap in use in level 1, 64-bit host, with SDL and X11 | not run | 21.1 MB (peak 21.3 MB) | PC only |
| CPU time per frame, level 1 start, 800x480, x86-64 | not run | 1.33 ms (3516 frames, 4668 ms of CPU) | PC only |

- **Memory.** The host heap number holds sdl12-compat, SDL2, SDL3 and X11
  with three screen-sized surfaces, and 64-bit pointers: it is an upper
  bound, not what the badge needs. The allocations over 200 KB that are the
  game's own: 5.16 MB sounds, 2.46 MB texture cache, the 8-bit screen
  canvas (384 KB at 800x480). The static data is 8.9 MB, like Descent 1,
  whose port has it in PSRAM. Descent 1 runs with this layout, and Descent
  II adds about 3 MB (22 kHz sounds) and saves the difference between a
  whole .pig and the 2.4 MB cache. If the badge is short: `-sound11k`
  (2.5 MB less) and `-lowmem` (1.4 MB cache).
- **Texture sets.** Six .pig files of 4.8 to 5.0 MB; only the one of the
  current level's palette is open, and bitmaps are paged in from it. A
  level change to another set reads from another file; no more RAM.
- **Movies.** `intro-h.mvl` (100 MB), `other-h.mvl` (104 MB),
  `robots-h.mvl` (17 MB), `robots-l.mvl` (5 MB). Not needed: `-nomovies`
  skips them and the game runs to level 1 and draws it. The first badge
  build passes `-nomovies`. The MVE player (libmve) is already in the
  build, as in the Descent port; whether the P4 decodes 640x480 films in
  time is not measured.
- **Code size.** The app is over the 2048K slot of the template's partition
  table (by 0x1d370 bytes). The table only feeds the build's size check, so
  the port takes tanmatsu-scummvm's table with one 3200K slot, the real
  limit of the launcher (50 pages). The image is 34 pages.
- **Frame time.** The PC number says only that the level draws; it is not a
  forecast. Descent 1 runs at about 15 frames a second in its levels on the
  badge (its README) with the same renderer, and Descent II's renderer is
  the same code (`common/texmap`, `similar/main/render.cpp`). Expect the
  same.
- **Sound.** 22050 Hz, 8-bit; the port's SDL audio shim resamples any rate
  up to 44100 Hz. Music is HMP on OPL3 as in Descent, with one more bank
  (`d2melod.bnk`: libADLMIDI's bank 6).

## Own app or inside the Descent app

**Own app, own repository, the same layout.** Reasons:

1. d1x and d2x are two programs from one tree: `DXX_BUILD_DESCENT` is a
   compile-time constant, and the shared `similar/` files are compiled
   once per game into namespaces `d1x` and `d2x`. One binary with both
   would hold two engines: about 2 x 1.1 MB of code (over the launcher's
   50-page limit with the rest of the app) and 2 x 8.9 MB of static data
   in PSRAM, with `main()` and the globals outside the namespaces to
   untangle. Upstream does not build that.
2. The released Descent app stays as it is; a player with only one of the
   games installs only that one; AppFS space is per app either way.
3. What is shared is the port layer and the patches. This repository
   copies them from tanmatsu-descent (0.1.1, 982d0bd) and changes 8 files.
   If both ports go on, the port layer should become one shared folder or
   submodule; noted in NOTES.md as an open question.

## After the scout

The badge runs are in NOTES.md, "On the badge": level 1 at 800x480 at 15.7
to 16.6 frames a second with 9.5 MB of PSRAM free, after two fixes the PC
could not show (fonts read again on every menu frame; file buffers as
large as the files).

## Risks left

- Levels of the other five texture sets, the films, saved games, the
  guide-bot, network play: not tried.
