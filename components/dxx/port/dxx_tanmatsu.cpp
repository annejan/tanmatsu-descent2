// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Starts DXX-Rebirth on its own task and gives it a way out.

#include "dxx_tanmatsu.h"
#include "autorun.h"
#include "display.h"
#include "esp_system.h"

#include "crashlog.h"
#include "sdlog.h"
#include "usb_hid.h"

#include "bsp/device.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_pm.h"
#include "esp_private/esp_clk.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/task.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <unistd.h>

static const char TAG[] = "descent2";

// similar/main/inferno.cpp
int main(int argc, char* argv[]);

// The renderer recurses through the level's segments; the stack lives in
// PSRAM. Descent II used 244 KB of it when it loaded level 1 (Descent 1
// has 256 KB): 12 KB were left.
#define GAME_STACK_SIZE (640 * 1024)

static TaskHandle_t game_handle = nullptr;

static void game_task(void* arg)
{
    (void)arg;
    // The game writes its settings, pilots and saved games in the folder of
    // argv[0], and looks there for descent2.hog and the other game files.
    // (Upstream's D2X_REBIRTH_HOME is read on unix only, not on this chip.)
    // PhysicsFS needs a home directory, or PHYSFS_init() fails.
    setenv("HOME", DXX_DATA_DIR, 1);
    // The films (*.mvl, 5 to 104 MB each) are not played yet: NOTES.md.
#if defined(DXX_AUTORUN) && defined(DXX_AUTORUN_DIR)
    // A test leaves the player's pilots and saved games alone.
    static const char* args[] = {DXX_AUTORUN_DIR "/d2x-rebirth", "-nomovies", "-notitles", "-hogdir", DXX_DATA_DIR};
#else
    static const char* args[] = {DXX_DATA_DIR "/d2x-rebirth", "-nomovies"};
#endif
    constexpr int argc = sizeof(args) / sizeof(args[0]);
    static char*  argv[argc + 1];
    for (int i = 0; i < argc; i++) {
        argv[i] = strdup(args[i]);  // main() takes char*, not const
    }

    ESP_LOGI(TAG, "Starting Descent II, data in %s", DXX_DATA_DIR);
    sdlog_flush();
    int result = main(argc, argv);
    ESP_LOGI(TAG, "Descent II returned %d", result);
    dxx_tanmatsu_quit();
}

// A failed allocation is logged at once: what was asked for, and what was
// left.
static void alloc_failed(size_t size, uint32_t caps, const char* function)
{
    ESP_LOGW(TAG,
             "Allocation of %u bytes (caps 0x%x) failed in %s; internal %u free, PSRAM %u free",
             (unsigned)size,
             (unsigned)caps,
             function ? function : "?",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
}

#ifndef DXX_RELEASE
// Every two seconds: is the game task alive, and how much memory is left.
// Free sizes only: the largest free block walks the heap with interrupts
// off, the panel's refresh comes late, and the screen blinks light blue.
static void heartbeat_task(void* arg)
{
    (void)arg;
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(2000));
        ESP_LOGI(TAG,
                 "alive: CPU %d MHz, internal %u free, PSRAM %u free, game stack %u words left",
                 esp_clk_cpu_freq() / 1000000,
                 (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                 (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM),
                 game_handle ? (unsigned)uxTaskGetStackHighWaterMark(game_handle) : 0u);
        sdlog_sync();
        // FAT writes a file's size only at fsync or close: without this,
        // stderr.txt (main.c) is empty after a crash.
        fsync(fileno(stderr));
    }
}
#endif

extern "C" void dxx_tanmatsu_start(void)
{
#if CONFIG_PM_ENABLE
    // The sdkconfig turns on dynamic frequency scaling. A game wants the CPU
    // at full speed all the time, not scaled down whenever a core idles.
    static esp_pm_lock_handle_t pm_lock;
    if (esp_pm_lock_create(ESP_PM_CPU_FREQ_MAX, 0, "descent2", &pm_lock) == ESP_OK) {
        esp_pm_lock_acquire(pm_lock);
    }
#endif
    heap_caps_register_failed_alloc_callback(alloc_failed);
    crashlog_report();
    crashlog_report_stall();
    esp_reset_reason_t reason = esp_reset_reason();
    if (reason == ESP_RST_PANIC || reason == ESP_RST_INT_WDT || reason == ESP_RST_TASK_WDT || reason == ESP_RST_WDT) {
        ESP_LOGW(TAG, "The previous run crashed (reset reason %d)", (int)reason);
    }

    BaseType_t res = xTaskCreatePinnedToCoreWithCaps(
        game_task, "descent2", GAME_STACK_SIZE, nullptr, 5, &game_handle, 0, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (res != pdPASS) {
        ESP_LOGE(TAG, "Could not start the game task");
    }
    // USB mice, gamepads and keyboards, once the game is under way
    usb_hid_start();
#ifndef DXX_RELEASE
    xTaskCreatePinnedToCore(heartbeat_task, "dxx-heartbeat", 3072, nullptr, 2, nullptr, 1);
#endif
}

// esp_restart() resets the other core where it stands and then writes the
// cache's registers. With the game task in the middle of a PPA call on that
// core (palette conversion, a cache write-back inside), the restart ended in
// a 'Store access fault' in Cache_WriteBack_All(), once in seven runs. So:
// no task of the port draws when the restart comes.
static void stop_drawing()
{
    if (game_handle != nullptr && xTaskGetCurrentTaskHandle() != game_handle) {
        // Not inside a critical section, so not inside a cache operation.
        vTaskSuspend(game_handle);
        for (int i = 0; i < 50 && eTaskGetState(game_handle) != eSuspended; i++) {
            vTaskDelay(1);
        }
    }
    display_stop();
    // A PPA job that the stopped game task waits for runs to its end. No
    // log line from here on: the game task may hold the lock of stdout.
    vTaskDelay(pdMS_TO_TICKS(30));
}

static void quit(bool careful, bool to_launcher)
{
    usb_hid_stop();
    fflush(stdout);
    fflush(stderr);
    fsync(fileno(stderr));  // stderr.txt: FAT writes the size only now
    sdlog_stop();
    if (careful) {
        stop_drawing();
    }
    if (to_launcher) {
        bsp_device_restart_to_launcher();
    } else {
        esp_restart();  // the launcher's choice of app stays: this app starts again
    }
    for (;;) {
        vTaskDelay(portMAX_DELAY);
    }
}

extern "C" void dxx_tanmatsu_quit(void)
{
    ESP_LOGI(TAG, "Quitting to the launcher");
#ifdef DXX_AUTORUN
    autorun_end();
#endif
    quit(true, true);
}

#ifdef DXX_AUTORUN
// For the exit test of autorun.c: restart into this app again, with or
// without the care above.
extern "C" void dxx_tanmatsu_restart_test(bool careful)
{
    quit(careful, false);
}
#endif

// The game calls exit() when it is done or gives up. On the badge that means
// going back to the launcher (linked with -Wl,--wrap=exit).
extern "C" [[noreturn]] void __wrap_exit(int status)
{
    ESP_LOGI(TAG, "exit(%d)", status);
    dxx_tanmatsu_quit();
    for (;;) {
    }
}

// Rebirth gives every file it opens for reading a buffer as large as the
// file (PHYSFSX_openReadBuffered(), common/misc/physfsx.cpp). Descent II
// keeps the level's .pig file open (4.9 MB) and reads the 5.2 MB sound file
// that way: with those buffers the first new game ran out of PSRAM on the
// badge. 64 KB is enough to make the card's reads large (linked with
// -Wl,--wrap=PHYSFS_setBuffer).
struct PHYSFS_File;
extern "C" int __real_PHYSFS_setBuffer(PHYSFS_File* handle, unsigned long long size);
extern "C" int __wrap_PHYSFS_setBuffer(PHYSFS_File* handle, unsigned long long size)
{
    constexpr unsigned long long limit = 64 * 1024;
    return __real_PHYSFS_setBuffer(handle, size > limit ? limit : size);
}

// Demo recordings carry a description of the build (similar/main/newdemo.cpp,
// nd_rbe()). Upstream's SCons file defines these in vers_id.cpp.
extern const char g_descent_CPPFLAGS[] = "";
extern const char g_descent_CXX[] = "riscv32-esp-elf-g++";
extern const char g_descent_CXXFLAGS[] = "";
extern const char g_descent_CXX_version[] = __VERSION__;
extern const char g_descent_LINKFLAGS[] = "";
extern const char g_descent_git_diffstat[] = "";
extern const char g_descent_git_status[] = "";

// The movie player sleeps with nanosleep(), which ESP-IDF's libc does not
// have. usleep() sleeps through FreeRTOS and busy-waits the remainder.
extern "C" int nanosleep(const struct timespec* req, struct timespec* rem)
{
    if (req == nullptr || req->tv_nsec < 0 || req->tv_nsec >= 1000000000L) {
        errno = EINVAL;
        return -1;
    }
    uint64_t us = (uint64_t)req->tv_sec * 1000000u + (uint64_t)req->tv_nsec / 1000u;
    while (us > 0) {
        useconds_t chunk = us > 1000000u ? 1000000u : (useconds_t)us;
        usleep(chunk);
        us -= chunk;
    }
    if (rem != nullptr) {
        rem->tv_sec = 0;
        rem->tv_nsec = 0;
    }
    return 0;
}
