// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Unattended test runs: see autorun.h.

#ifndef DXX_RELEASE

#include "autorun.h"

#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "bsp/device.h"
#include "dxx_tanmatsu.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdl12_tanmatsu.h"
#include "sdlog.h"

static char const TAG[] = "autorun";

#define TRIGGER DXX_DATA_DIR "/autorun.txt"
#define DONE    DXX_DATA_DIR "/autorun-done.txt"
#define MARKER  DXX_DATA_DIR "/autorun-running.txt"

#define MAX_STEPS 96
#define SYM_SHOT  (-1)  // not a key: save the picture on the panel
typedef struct {
    uint32_t wait_ms;
    int      sym;
    bool     down;
} step_t;

static step_t   steps[MAX_STEPS];
static int      n_steps, next_step;
static unsigned run_seconds;
static bool     active;

static int sym_of(const char* name)
{
    static const struct {
        const char* name;
        int         sym;
    } names[] = {
        {"enter", SDLK_RETURN}, {"esc", SDLK_ESCAPE}, {"up", SDLK_UP},       {"down", SDLK_DOWN},
        {"left", SDLK_LEFT},    {"right", SDLK_RIGHT}, {"space", SDLK_SPACE}, {"ctrl", SDLK_LCTRL},
        {"alt", SDLK_LALT},     {"tab", SDLK_TAB},
    };
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        if (strcmp(name, names[i].name) == 0) {
            return names[i].sym;
        }
    }
    if (name[1] == '\0' && ((name[0] >= 'a' && name[0] <= 'z') || (name[0] >= '0' && name[0] <= '9'))) {
        return name[0];  // SDL 1.2 key symbols are the ASCII characters
    }
    return SDLK_UNKNOWN;
}

static void add_step(uint32_t wait_ms, int sym, bool down)
{
    if (n_steps < MAX_STEPS) {
        steps[n_steps++] = (step_t){wait_ms, sym, down};
    }
}

// Its own task: the app leaves on time from any loop of the engine.
static void timer_task(void* arg)
{
    (void)arg;
    vTaskDelay(pdMS_TO_TICKS(run_seconds * 1000u));
    ESP_LOGI(TAG, "AUTORUN time is up after %u s: internal %u free, PSRAM %u free (lowest %u)", run_seconds,
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL), (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM),
             (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM));
    remove(MARKER);
    ESP_LOGI(TAG, "AUTORUN done");
    dxx_tanmatsu_quit();
    vTaskDelete(NULL);
}

void autorun_begin(void)
{
    struct stat st;
    if (stat(MARKER, &st) == 0) {
        // The run before crashed or hung and the app started again: do not
        // sit in the menu with nobody at the badge.
        remove(MARKER);
        ESP_LOGW(TAG, "AUTORUN the run before did not finish: back to the launcher");
        ESP_LOGI(TAG, "AUTORUN done");
        sdlog_stop();
        bsp_device_restart_to_launcher();
        for (;;) {
            vTaskDelay(portMAX_DELAY);
        }
    }
    FILE* f = fopen(TRIGGER, "r");
    if (f == NULL) {
        return;
    }
    char name[48] = "", line[64];
    if (fgets(name, sizeof(name), f) != NULL) {
        name[strcspn(name, "\r\n")] = '\0';
    }
    if (fgets(line, sizeof(line), f) == NULL || sscanf(line, "%u", &run_seconds) != 1) {
        run_seconds = 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        unsigned ms = 0;
        char     key[16] = "", how[8] = "tap";
        if (sscanf(line, "%u %15s %7s", &ms, key, how) < 2) {
            continue;
        }
        if (strcmp(key, "shot") == 0) {
            add_step(ms, SYM_SHOT, true);
            continue;
        }
        const int sym = sym_of(key);
        if (sym == SDLK_UNKNOWN) {
            ESP_LOGW(TAG, "AUTORUN unknown key '%s'", key);
            continue;
        }
        if (strcmp(how, "tap") == 0) {
            add_step(ms, sym, true);
            add_step(80, sym, false);
        } else {
            add_step(ms, sym, strcmp(how, "down") == 0);
        }
    }
    fclose(f);
    // Before the run: a crash must not start the same run again.
    remove(DONE);
    rename(TRIGGER, DONE);
    if (run_seconds == 0) {
        return;
    }
    f = fopen(MARKER, "w");
    if (f != NULL) {
        fclose(f);
    }
    active = true;
    ESP_LOGI(TAG, "AUTORUN start: %s, %u s, %d key events", name, run_seconds, n_steps);
    xTaskCreatePinnedToCore(timer_task, "autorun", 4096, NULL, 3, NULL, 1);
}

bool autorun_next_key(int* sym, bool* down)
{
    // The script's clock runs only while the game polls its input, and at
    // most 100 ms a poll: a long load does not use up the waits.
    static int64_t  last_us;
    static uint32_t waited_ms;
    if (!active || next_step >= n_steps) {
        return false;
    }
    const int64_t now = esp_timer_get_time();
    if (last_us != 0) {
        const int64_t dt = (now - last_us) / 1000;
        waited_ms += (uint32_t)(dt > 100 ? 100 : dt);
    }
    last_us = now;
    if (waited_ms < steps[next_step].wait_ms) {
        return false;
    }
    waited_ms = 0;
    if (steps[next_step].sym == SYM_SHOT) {
        static int shots;
        char       path[48];
        snprintf(path, sizeof(path), DXX_DATA_DIR "/shot%d.raw", ++shots);
        sdl12_video_dump(path);
        last_us = esp_timer_get_time();  // the write is not polling time
        next_step++;
        return false;
    }
    *sym      = steps[next_step].sym;
    *down     = steps[next_step].down;
    if (*down) {
        ESP_LOGI(TAG, "AUTORUN key %d (step %d of %d)", *sym, next_step + 1, n_steps);
    }
    next_step++;
    return true;
}

#endif  // DXX_RELEASE
