#include "os_thread.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

static const os_thread_ops_t* s_ops = NULL;

void os_thread_register_ops(const os_thread_ops_t* ops) { s_ops = ops; }

os_thread_t os_thread_create(const char* name, uint32_t stack_size, uint32_t prio, os_thread_entry_t entry, void* arg) {
    if (!s_ops || !s_ops->create) return NULL;
    return s_ops->create(name, stack_size, prio, entry, arg);
}

void os_thread_delete(os_thread_t thread) {
    if (s_ops && s_ops->delete) s_ops->delete(thread);
}

void os_thread_sleep_ms(uint32_t ms) {
    if (s_ops && s_ops->sleep_ms) s_ops->sleep_ms(ms);
}
