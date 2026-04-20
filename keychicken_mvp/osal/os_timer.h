#ifndef OS_TIMER_H
#define OS_TIMER_H

#include "os_def.h"

typedef void* os_timer_t;
typedef void (*os_timer_cb_t)(void* arg);

typedef struct {
    os_timer_t (*create)(const char* name, uint32_t period_ms, bool is_periodic, os_timer_cb_t cb, void* arg);
    void (*delete)(os_timer_t timer);
    bool (*start)(os_timer_t timer);
    bool (*stop)(os_timer_t timer);
} os_timer_ops_t;

void os_timer_register_ops(const os_timer_ops_t* ops);

os_timer_t os_timer_create(const char* name, uint32_t period_ms, bool is_periodic, os_timer_cb_t cb, void* arg);
void os_timer_delete(os_timer_t timer);
bool os_timer_start(os_timer_t timer);
bool os_timer_stop(os_timer_t timer);

#endif // OS_TIMER_H
