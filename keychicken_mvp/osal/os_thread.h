#ifndef OS_THREAD_H
#define OS_THREAD_H

#include "os_def.h"

typedef void* os_thread_t;
typedef void (*os_thread_entry_t)(void* arg);

typedef struct {
    os_thread_t (*create)(const char* name, uint32_t stack_size, uint32_t prio, os_thread_entry_t entry, void* arg);
    void (*delete)(os_thread_t thread);
    void (*sleep_ms)(uint32_t ms);
} os_thread_ops_t;

void os_thread_register_ops(const os_thread_ops_t* ops);

os_thread_t os_thread_create(const char* name, uint32_t stack_size, uint32_t prio, os_thread_entry_t entry, void* arg);
void os_thread_delete(os_thread_t thread);
void os_thread_sleep_ms(uint32_t ms);

#endif // OS_THREAD_H
