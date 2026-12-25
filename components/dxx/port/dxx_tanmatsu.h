// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Starts DXX-Rebirth on the badge.

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define DXX_SD_MOUNT "/sd"
#define DXX_DATA_DIR "/sd/descent2"

/// Start the game on its own task. Returns at once.
void dxx_tanmatsu_start(void);

/// Leave the game and return to the launcher. Does not return.
void dxx_tanmatsu_quit(void);

/// Debug builds, the exit test: restart into this app, with (true) or without
/// the stop of all drawing that dxx_tanmatsu_quit() does.
void dxx_tanmatsu_restart_test(bool careful);

#ifdef __cplusplus
}
#endif
