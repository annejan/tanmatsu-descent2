# Descent II for Tanmatsu

Descent II (1996) for the Tanmatsu badge (ESP32-P4) from Nicolai Electronics
and Badge.Team. The game runs on [DXX-Rebirth](https://github.com/dxx-rebirth/dxx-rebirth)
(d2x), the maintained version of the source code that Parallax Software
released, with its software renderer. It is the sister of
[tanmatsu-descent](https://github.com/annejan/tanmatsu-descent) and shares
its port layer.

> **Status: version 0.1.3.** Version 0.1.0 was played on the badge by one
> person at 800x480 with a USB mouse and a controller: picture, sound and
> play are good. Tested with scripted keys on the badge: the menus, level 1
> at each resolution (about 16 frames a second at 800x480, 41 at 400x240),
> a save, Quit from the menu, ten minutes in level 1 without a crash.
>
> New in 0.1.3: reading or writing the SD card could fail when the badge's fast
> memory was full; that is repaired. Checked on the badge by script, not by hand.
>
> New in 0.1.2, tested by script and not by hand: the game starts at the volume set
> in the launcher, and a short press of a gamepad's d-pad or stick is not lost
> in the menus. Tested on a PC.
>
> Version 0.1.1 was tested on the badge with scripted gamepad buttons: save,
> load and save again in level 1, with the right picture in the list of saved
> games.
>
> Known limits: the films are not played; only the first levels were played;
> network play is not supported. In one of 37 scripted test runs of an earlier build the
> badge reported a fault while it restarted to the launcher (it reached the
> launcher all the same); the cause is not known.
> [NOTES.md](NOTES.md) has the numbers and what nobody has tried yet, and
> [CHANGELOG.md](CHANGELOG.md) the versions.

## Game data

This repository and the app do not include game data. Copy these files of
the full game (GOG or Steam; Steam keeps them in
`steamapps/common/Descent 2/descent2`) to `/descent2` on the SD card:

- `descent2.hog`, `descent2.ham`
- `descent2.s22` (the sounds at 22 kHz; `descent2.s11` with `-sound11k`)
- `groupa.pig`, `water.pig`, `fire.pig`, `ice.pig`, `alien1.pig`,
  `alien2.pig` (one texture set per group of levels; `groupa.pig` is
  enough for levels 1 to 4)
- optional: the `missions` folder

The `.mvl` files are the films; the app does not play them yet.

The music plays on an emulated OPL3 FM chip, as on a Sound Blaster, with the
instrument banks of the DOS game. To turn it off, choose "No music" in
Options, Sound & music.

The game keeps its settings (`descent.cfg`), pilots and saved games in
`/descent2`. Extra arguments for the engine go in `/descent2/d2x.ini`, one
per line (for example `-sound11k` or `-lowmem`).

## Screen resolution

Options, Graphics, Screen resolution sets the size of the game's picture.
The change is at once and is kept in `/descent2/descent.cfg`. The badge
scales each size to its 800x480 panel. Measured on the badge in level 1
(debug build, unattended runs):

| Mode | On the panel | Scale | Menu (pilot list) | Level 1 | Game, a frame | Conversion | PSRAM free in the level | Lowest |
|---|---|---|---|---|---|---|---|---|
| 800x480 (default) | 800x480, full | 1.0 | 7.5 to 10.8 fps | 15.3 to 16.2 fps | 54 to 57 ms | 7.9 ms | 9.48 MB | 3.48 MB |
| 640x480 | 640x480, bars left and right | 1.0 | 8.1 to 11.1 fps | 19.8 to 21.5 fps | 40 to 44 ms | 6.4 ms | 9.82 MB | 3.86 MB |
| 400x240 | 800x480, full | 2.0 | 34 to 38 fps | 38.6 to 42.7 fps | 17 to 21 ms | 2.6 to 3.2 ms | 11.10 MB | 5.35 MB |
| 320x240 | 640x480, bars left and right | 2.0 | 36 to 39 fps | 42.3 to 45.8 fps | 14 to 18 ms | 2.2 ms | 11.19 MB | 5.44 MB |
| 320x200 | 760x475 | 2.375 | 37 to 43 fps | 43.6 to 46.0 fps | 12 to 15 ms | 1.8 ms | 11.25 MB | 5.51 MB |
| 640x400 (custom values only) | 760x475 | 1.1875 | 21 to 26 fps | 21.1 to 23.3 fps | 37 to 42 ms | 5.5 ms | 10.29 MB | 4.55 MB |

A first start uses 800x480. From 640x480 up the game uses its large fonts
and menu art, below that the small ones of the 1996 low-resolution mode.
"Use custom values" takes any size from 320x200 to 800x480.

## Controls

The keys are Descent II's own (the guide-bot, afterburner and other keys new in Descent II are in Options, Controls). The defaults are:

| Key | Action |
|---|---|
| Arrow keys | Pitch and turn |
| W, S | Forward, backward |
| A, D | Slide left, right |
| C, X | Slide up, down |
| Q, E | Bank left, right |
| Left space bar | Fire primary weapon (left Ctrl) |
| Middle space bar | Fire secondary weapon (space) |
| Right space bar | Slide on: the arrow keys slide the ship (left Alt) |
| F | Drop a flare |
| B | Drop a bomb |
| Comma, period | Next primary, secondary weapon |
| R | Rear view |
| Tab | Automap |
| Esc | Menu |
| Volume keys | Volume, until the game ends. It starts at the volume set in the launcher |
| Purple diamond (F6) | Show or hide the frame rate |

You can change all of them in Options, Controls.

A USB mouse, gamepad or keyboard in the USB-A host port also works. The USB port
starts a few seconds after the game. New pilots have the mouse and the
joystick turned on; for a pilot made with an older version, turn them on in
Options, Controls. The mouse steers the ship and has a pointer in the menus.
The gamepad is twin-stick: the right stick pitches and turns, the left
stick slides left and right and is the throttle. Button 1 fires the primary
weapon and button 2 the secondary. Assign the other buttons and the d-pad
in Options, Controls, Customize joystick. Start opens the menu in flight, as
Esc does. In the menus the d-pad and the left stick move, button 1 chooses
and button 2 goes back.

To stop playing, choose Quit in the main menu: the badge then returns to the
launcher. The power button also returns to the launcher.

## Building

Install ESP-IDF v6.0.2 (`make prepare`), or put the path of an existing copy
in a file called `.IDF_PATH`. Then:

```sh
git clone --recursive https://github.com/annejan/tanmatsu-descent2.git
cd tanmatsu-descent2
make build DEVICE=tanmatsu
make badgelink                      # once, gets the upload tool
make install DEVICE=tanmatsu        # upload the app over USB
make run DEVICE=tanmatsu            # start it
```

`make install-sd` puts the app on the SD card instead, in
`/sd/apps/com.annejan.descent2`. The launcher copies it into the app memory
(AppFS) when it starts and can remove that copy again when space runs out,
so the app takes no AppFS space when it is not in use. `make uninstall-appfs`
removes a copy that `make install` put in AppFS. `BIN=` uploads another
binary, such as `descent2-tanmatsu.bin` from a release.

The app is in the badge's app store (the launcher's Repository menu) as
"Descent II" (the store's
[pull request 367](https://github.com/Nicolai-Electronics/app-repository/pull/367));
each release also has `descent2-tanmatsu.bin` on its GitHub
page.

The debug build also runs unattended: `autorun.txt` holds a name, the seconds
to run and scripted keys (`components/dxx/port/autorun.h`). With `make build
AUTORUN_DIR=/sd/<folder>` that file, its results and the run's pilots and
saved games are in a folder of their own.

This is the debug build. It writes a log to `/sd/descent2/log.txt` and the
engine's messages to `/sd/descent2/stderr.txt`. After a crash, it writes a
report to the log of the next run. Add `RELEASE=1` to `make build` and
`make install` for the release build, which leaves all that out.

The tests on a PC need gcc and the components that a first `make build` gets:

```sh
test/run.sh
```

They check a gamepad's short presses and the launcher's volume.

## How it works

- `components/dxx/rebirth` is DXX-Rebirth as a git submodule, without
  changes. Upstream builds with SCons and a configure step. Instead,
  `components/dxx/CMakeLists.txt` lists the sources of a Descent II build
  without OpenGL, and `port/dxxsconf.h` replaces the configure result.
- Rebirth's software renderer only exists on SDL 1.2. `shim/` has the SDL 1.2
  headers from [sdl12-compat](https://github.com/libsdl-org/sdl12-compat),
  and `port/sdl12_*.c` implements the part of SDL 1.2 that the engine uses:
  - `sdl12_video.c` converts the game's 8-bit picture to RGB565 with the
    P4's Pixel Processing Accelerator (PPA): its blending engine reads the
    picture through the palette. `display.c` (from tanmatsu-redalert) then
    uses the PPA on the second core to scale and rotate the picture onto
    the 800×480 panel.
  - `sdl12_events.c` converts the BSP's PC scancodes into SDL 1.2 key
    events, and the USB mouse and gamepad into SDL 1.2 mouse and joystick
    events. `usb_hid.c` runs the USB host with `components/badge_hid`
    (konsool-HID's, as in tanmatsu-duke3d, changed so that it does not
    fill the BSP's input queue and keeps the gamepad's last 16 changes, so
    that a press shorter than a frame is not lost).
  - `sdl12_audio.c` converts the game's 22050 Hz 8-bit sound to the
    codec's 44100 Hz 16-bit stereo. `audio.c` sends it to the codec.
    `tpk_audio_launcher.c` (from tanmatsu-port-kit) reads the launcher's
    volume.
  - `sdl12_image.c` reads the PCX pictures of the title screens and
    briefings.
- Rebirth plays its built-in HMP music through SDL_mixer, or on Windows
  through the system's MIDI player. The build uses a copy of `songs.cpp`
  that takes the Windows path. `port/music_tanmatsu.cpp` converts each song
  to MIDI with Rebirth's `hmp2mid()` and plays it on
  [libADLMIDI](https://github.com/Wohlstand/libADLMIDI). The audio task on
  the second core adds the music to the game's sound. The OPL3 runs at
  22050 Hz and is upsampled, which takes about 30% of the second core.
- `components/adlmidi` builds libADLMIDI (a git submodule) as an ESP-IDF
  component that other badge apps can use. It has only the DOSBox OPL3
  emulator, which runs from IRAM, and only the instrument banks that the app
  asks for. It also fixes `adl_setRunAtPcmRate()`, which libADLMIDI ignores
  when the chips already exist. Its `CMakeLists.txt` lists the options.
- `components/esp_driver_ppa` is ESP-IDF's PPA driver with one addition:
  `ppa_blend_set_l8_clut()` lets the blending engine read 8-bit pixels
  through a colour table (L8), which the driver does not offer yet. The
  project's copy replaces ESP-IDF's.
- `components/physfs` builds [PhysicsFS](https://icculus.org/physfs/) (a
  git submodule), which Rebirth uses for all file access.
- `port/dxx_prefix.h` is included before every engine source. The
  toolchain makes `int32_t` a `long`, and Rebirth expects an `int`.
- `port/dxx_tanmatsu.cpp` starts the game on a task with a 640 KB stack in
  PSRAM. When the game exits, the badge returns to the launcher.
- `port/fonts_tanmatsu.cpp` keeps the menus from reading the fonts again on
  every frame, and `dxx_tanmatsu.cpp` limits the engine's file buffers to
  64 KB (they were as large as each file).
- `linker.lf` puts the engine's static data in PSRAM.
- There is no stall detector: nothing ends a game that hangs while the
  interrupts still work. Then switch the badge off. ESP-IDF's interrupt
  watchdog restarts the badge when the interrupts stand still for 300 ms.
  After a crash the release goes back to the launcher.
- `partition_tables/16M.csv` has one 3200K app slot: the app is larger than
  the template's 2048K slot, and the table only feeds the build's size
  check (the launcher loads up to 50 pages of 64K).

## Licence

Descent II for Tanmatsu is licensed like DXX-Rebirth: under the GNU General
Public License, version 3, with the additional permission for the code under
the original Parallax licence. [LICENSE](LICENSE) is Rebirth's
`COPYING.txt`, with the Parallax licence. The Parallax licence permits
non-commercial use only.

Some parts keep their own licence:

| Part | Licence |
|---|---|
| DXX-Rebirth (`components/dxx/rebirth`) | GPL-3.0 with the Parallax licence |
| Tanmatsu port (`main/`, `components/dxx/port/`) | GPL-3.0-or-later |
| `port/display.c`, `port/display.h` (from tanmatsu-lara) | MIT |
| `port/sdlog.c`, `port/sdlog.h`, `port/audio.c`, `port/audio.h` (from tanmatsu-lara) | BSD-2-Clause |
| `port/tpk_audio_launcher.c`, `port/tpk_audio_launcher.h` (from tanmatsu-port-kit) | BSD-2-Clause |
| `port/cardtest.c`, `port/cardtest.h` (from tanmatsu-jazz2) | MIT |
| SDL 1.2 headers (`components/dxx/shim/`) | Zlib |
| PhysicsFS (`components/physfs/physfs`) | Zlib |
| libADLMIDI (`components/adlmidi/libADLMIDI`) | GPL-3.0-or-later, with parts under GPL-2.0-or-later, LGPL-2.1-or-later, MIT and BSL-1.0 |
| libADLMIDI component glue (`components/adlmidi`) | MIT |
| PPA driver (`components/esp_driver_ppa`, from ESP-IDF) | Apache-2.0 |
| USB HID host (`components/badge_hid`, from konsool-HID) | MIT, and Unlicense OR CC0-1.0 |
| Letters of the message screens (`main/unscii_16.h`, from [unscii-16 by Viznut](http://viznut.fi/unscii/)) | CC0-1.0 |
| Motion sensor driver (nicolaielectronics/bmi270, which the BSP brings with it; the game does not use it) | BSD-3-Clause |
| Build scaffolding from tanmatsu-template | CC0-1.0 |
| Icons (`metadata/icon*.png`, drawn by `tools/mkicon.py`) | CC0-1.0 |

The project follows the [REUSE](https://reuse.software/) specification. Run
`reuse --include-submodules lint` to check.

Descent is a trademark of Interplay Productions. This project is not
affiliated with or endorsed by Interplay or Parallax Software.
