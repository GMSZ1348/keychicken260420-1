#include "os_queue.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

static const os_queue_ops_t* s_ops = NULL;

void os_queue_register_ops(const os_queue_ops_t* ops) { s_ops = ops; }

os_queue_t os_queue_create(uint32_t length, uint32_t item_size) {
    if (!s_ops || !s_ops->create) return NULL;
    return s_ops->create(length, item_size);
}

void os_queue_delete(os_queue_t queue) {
    if (s_ops && s_ops->delete) s_ops->delete(queue);
}

bool os_queue_send(os_queue_t queue, const void* item, uint32_t wait_ms) {
    if (!s_ops || !s_ops->send) return false;
    return s_ops->send(queue, item, wait_ms);
}

bool os_queue_recv(os_queue_t queue, void* item, uint32_t wait_ms) {
    if (!s_ops || !s_ops->recv) return false;
    return s_ops->recv(queue, item, wait_ms);
}
