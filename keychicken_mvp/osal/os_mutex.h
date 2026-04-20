#ifndef OS_MUTEX_H
#define OS_MUTEX_H

#include "os_def.h"

typedef void* os_mutex_t;

typedef struct {
    os_mutex_t (*create)(void);
    void (*delete)(os_mutex_t mutex);
    bool (*take)(os_mutex_t mutex, uint32_t wait_ms);
    bool (*give)(os_mutex_t mutex);
} os_mutex_ops_t;

void os_mutex_register_ops(const os_mutex_ops_t* ops);

os_mutex_t os_mutex_create(void);
void os_mutex_delete(os_mutex_t mutex);
bool os_mutex_take(os_mutex_t mutex, uint32_t wait_ms);
bool os_mutex_give(os_mutex_t mutex);

#endif // OS_MUTEX_H
