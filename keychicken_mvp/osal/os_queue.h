#ifndef OS_QUEUE_H
#define OS_QUEUE_H

#include "os_def.h"

typedef void* os_queue_t;

typedef struct {
    os_queue_t (*create)(uint32_t length, uint32_t item_size);
    void (*delete)(os_queue_t queue);
    bool (*send)(os_queue_t queue, const void* item, uint32_t wait_ms);
    bool (*recv)(os_queue_t queue, void* item, uint32_t wait_ms);
} os_queue_ops_t;

void os_queue_register_ops(const os_queue_ops_t* ops);

os_queue_t os_queue_create(uint32_t length, uint32_t item_size);
void os_queue_delete(os_queue_t queue);
bool os_queue_send(os_queue_t queue, const void* item, uint32_t wait_ms);
bool os_queue_recv(os_queue_t queue, void* item, uint32_t wait_ms);

#endif // OS_QUEUE_H
