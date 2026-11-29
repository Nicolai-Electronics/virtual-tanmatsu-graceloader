#pragma once

// Minimal desktop stand-in for ESP-IDF/FreeRTOS's freertos/FreeRTOS.h.
// The SDL target runs on the host OS, not on FreeRTOS, so this provides just
// enough of the API surface for the BSP headers and app_main.c to compile
// and behave correctly: opaque handle types, the handful of macros used by
// callers, and a queue implementation (see freertos/queue.h) backed by a
// mutex-protected ring buffer.

#include <stdint.h>

typedef uint32_t TickType_t;
typedef int      BaseType_t;
typedef unsigned int UBaseType_t;

#define pdTRUE  1
#define pdFALSE 0
#define pdPASS  1
#define pdFAIL  0

#define portMAX_DELAY ((TickType_t)0xFFFFFFFFu)

// Kernel tick rate. app.so was compiled against the real ESP-IDF headers,
// where pdMS_TO_TICKS() scales milliseconds by configTICK_RATE_HZ, and the
// badge's sdkconfig sets CONFIG_FREERTOS_HZ to 100 -- so a tick the guest
// asks to wait for is 10 ms of wall-clock time. These waits run in this
// process (see src/compat/freertos_queue.c), so this is the same kernel the
// guest sees: keep the rate identical, or every timeout an app asks for
// arrives 10x early and every xTaskGetTickCount() delta it takes is 10x big.
#define configTICK_RATE_HZ 100

#define portTICK_PERIOD_MS ((TickType_t)(1000 / configTICK_RATE_HZ))
#define pdMS_TO_TICKS(ms) ((TickType_t)(((uint64_t)(ms) * configTICK_RATE_HZ) / 1000U))
#define pdTICKS_TO_MS(ticks) ((TickType_t)(((uint64_t)(ticks) * 1000U) / configTICK_RATE_HZ))

// Width of one of those ticks in microseconds, for the wall-clock waits the
// compat layer runs on the guest's behalf.
#define FREERTOS_TICK_PERIOD_US (1000000 / configTICK_RATE_HZ)

typedef struct queue_definition*     QueueHandle_t;
typedef struct semaphore_definition* SemaphoreHandle_t;
typedef struct task_definition*      TaskHandle_t;
typedef struct timer_definition*     TimerHandle_t;

// Desktop-port-only extension (not part of the real FreeRTOS API): the
// blocking queue/semaphore waits below run on whichever thread calls them,
// so this hook lets the SDL event pump run cooperatively from inside those
// waits instead of requiring a dedicated thread for SDL. Set by bsp_input.c.
void freertos_compat_set_idle_hook(void (*hook)(void));

// Desktop-port-only extensions used by the emulator's RISC-V task shim
// (emulator/src/shims/freertos_shim.c): records which host thread is the
// "main" one (the idle hook must only ever run there, see
// freertos_queue.c), and exposes one idle-hook step for a guest that wants
// to yield briefly without waiting a whole tick.
void freertos_compat_mark_main_thread(void);
void freertos_compat_poll_idle(void);

// Sleep for `ticks` kernel ticks (FREERTOS_TICK_PERIOD_US each) while keeping
// the idle hook running, so the host stays responsive while the guest blocks.
void freertos_compat_wait_ticks(TickType_t ticks);
