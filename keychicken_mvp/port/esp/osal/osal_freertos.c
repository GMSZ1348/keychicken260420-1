#include "os_thread.h"

#include "os_queue.h"

#include "os_mutex.h"

#include "os_timer.h"



#include "freertos/FreeRTOS.h"

#include "freertos/task.h"

#include "freertos/queue.h"

#include "freertos/semphr.h"

#include "freertos/timers.h"



/* ================== THREAD ================== */

static os_thread_t freertos_thread_create(const char* name, uint32_t stack_size, uint32_t prio, os_thread_entry_t entry, void* arg) {

    TaskHandle_t handle = NULL;

    xTaskCreate(entry, name, stack_size, arg, prio, &handle);

    return (os_thread_t)handle;

}

static void freertos_thread_delete(os_thread_t thread) {

    if (thread) vTaskDelete((TaskHandle_t)thread);

}

static void freertos_thread_sleep_ms(uint32_t ms) {

    vTaskDelay(pdMS_TO_TICKS(ms));

}

static const os_thread_ops_t s_freertos_thread_ops = {

    .create = freertos_thread_create,

    .delete = freertos_thread_delete,

    .sleep_ms = freertos_thread_sleep_ms

};



/* ================== QUEUE ================== */

static os_queue_t freertos_queue_create(uint32_t length, uint32_t item_size) {

    return (os_queue_t)xQueueCreate(length, item_size);

}

static void freertos_queue_delete(os_queue_t queue) {

    if (queue) vQueueDelete((QueueHandle_t)queue);

}

static bool freertos_queue_send(os_queue_t queue, const void* item, uint32_t wait_ms) {

    TickType_t ticks = (wait_ms == OS_WAIT_FOREVER) ? portMAX_DELAY : pdMS_TO_TICKS(wait_ms);

    return xQueueSend((QueueHandle_t)queue, item, ticks) == pdTRUE;

}

static bool freertos_queue_recv(os_queue_t queue, void* item, uint32_t wait_ms) {

    TickType_t ticks = (wait_ms == OS_WAIT_FOREVER) ? portMAX_DELAY : pdMS_TO_TICKS(wait_ms);

    return xQueueReceive((QueueHandle_t)queue, item, ticks) == pdTRUE;

}

static const os_queue_ops_t s_freertos_queue_ops = {

    .create = freertos_queue_create,

    .delete = freertos_queue_delete,

    .send = freertos_queue_send,

    .recv = freertos_queue_recv

};



/* ================== MUTEX ================== */

static os_mutex_t freertos_mutex_create(void) {

    return (os_mutex_t)xSemaphoreCreateMutex();

}

static void freertos_mutex_delete(os_mutex_t mutex) {

    if (mutex) vSemaphoreDelete((SemaphoreHandle_t)mutex);

}

static bool freertos_mutex_take(os_mutex_t mutex, uint32_t wait_ms) {

    TickType_t ticks = (wait_ms == OS_WAIT_FOREVER) ? portMAX_DELAY : pdMS_TO_TICKS(wait_ms);

    return xSemaphoreTake((SemaphoreHandle_t)mutex, ticks) == pdTRUE;

}

static bool freertos_mutex_give(os_mutex_t mutex) {

    return xSemaphoreGive((SemaphoreHandle_t)mutex) == pdTRUE;

}

static const os_mutex_ops_t s_freertos_mutex_ops = {

    .create = freertos_mutex_create,

    .delete = freertos_mutex_delete,

    .take = freertos_mutex_take,

    .give = freertos_mutex_give

};



/* ================== TIMER ================== */

static os_timer_t freertos_timer_create(const char* name, uint32_t period_ms, bool is_periodic, os_timer_cb_t cb, void* arg) {

    TimerHandle_t handle = xTimerCreate(name, pdMS_TO_TICKS(period_ms), (is_periodic ? pdTRUE : pdFALSE), arg, (TimerCallbackFunction_t)cb);

    return (os_timer_t)handle;

}

static void freertos_timer_delete(os_timer_t timer) {

    if (timer) xTimerDelete((TimerHandle_t)timer, portMAX_DELAY);

}

static bool freertos_timer_start(os_timer_t timer) {

    return xTimerStart((TimerHandle_t)timer, 0) == pdPASS;

}

static bool freertos_timer_stop(os_timer_t timer) {

    return xTimerStop((TimerHandle_t)timer, 0) == pdPASS;

}

static const os_timer_ops_t s_freertos_timer_ops = {

    .create = freertos_timer_create,

    .delete = freertos_timer_delete,

    .start = freertos_timer_start,

    .stop = freertos_timer_stop

};



/* ================== GLOBAL INJECTION ================== */

void port_esp32_inject_osal(void) {

    os_thread_register_ops(&s_freertos_thread_ops);

    os_queue_register_ops(&s_freertos_queue_ops);

    os_mutex_register_ops(&s_freertos_mutex_ops);

    os_timer_register_ops(&s_freertos_timer_ops);

}

