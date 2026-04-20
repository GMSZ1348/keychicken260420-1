#include "os_timer.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

static const os_timer_ops_t* s_ops = NULL;

void os_timer_register_ops(const os_timer_ops_t* ops) { s_ops = ops; }

os_timer_t os_timer_create(const char* name, uint32_t period_ms, bool is_periodic, os_timer_cb_t cb, void* arg) {
    if (!s_ops || !s_ops->create) return NULL;
    return s_ops->create(name, period_ms, is_periodic, cb, arg);
}

void os_timer_delete(os_timer_t timer) {
    if (s_ops && s_ops->delete) s_ops->delete(timer);
}

bool os_timer_start(os_timer_t timer) {
    if (!s_ops || !s_ops->start) return false;
    return s_ops->start(timer);
}

bool os_timer_stop(os_timer_t timer) {
    if (!s_ops || !s_ops->stop) return false;
    return s_ops->stop(timer);
}
