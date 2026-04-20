#include "os_mutex.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

static const os_mutex_ops_t* s_ops = NULL;

void os_mutex_register_ops(const os_mutex_ops_t* ops) { s_ops = ops; }

os_mutex_t os_mutex_create(void) {
    if (!s_ops || !s_ops->create) return NULL;
    return s_ops->create();
}

void os_mutex_delete(os_mutex_t mutex) {
    if (s_ops && s_ops->delete) s_ops->delete(mutex);
}

bool os_mutex_take(os_mutex_t mutex, uint32_t wait_ms) {
    if (!s_ops || !s_ops->take) return false;
    return s_ops->take(mutex, wait_ms);
}

bool os_mutex_give(os_mutex_t mutex) {
    if (!s_ops || !s_ops->give) return false;
    return s_ops->give(mutex);
}
