// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Unattended test runs (debug builds only): a trigger file on the card
// starts a run with scripted keys and a timed return to the launcher.
//
// /sd/descent2/autorun.txt:
//   line 1   a name for the run, for the log
//   line 2   seconds until the app leaves
//   more     <ms> <key> [tap|down|up]: wait <ms> of input polling after the
//            line before, then send the key. Keys: enter esc up down left
//            right space ctrl alt tab, or one character (a to z, 0 to 9).
//            <ms> shot: save the picture on the panel as shot<n>.raw
//            (tools/shot2png.py).

#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Reads the trigger file and starts the timer. Call once, with the SD log
/// running, before the game starts. Does not return when the run before did
/// not finish: it goes back to the launcher.
void autorun_begin(void);

/// The app leaves for the launcher: an unattended run is over.
void autorun_end(void);

/// The exit test: with /sd/descent2/exitloop.txt on the card this start is one
/// of a row of starts that each restart into the app (autorun.c). `crashed`:
/// the start reports a crash of the run before. True when this start is one.
bool autorun_exit_loop(bool crashed);

/// From SDL_PumpEvents(): the next scripted key that is due, as an SDL 1.2
/// key symbol. False when there is none.
bool autorun_next_key(int* sym, bool* down);

#ifdef __cplusplus
}
#endif
