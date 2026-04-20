#include "hal_flash.h"
#include <stddef.h>

static const hal_flash_ops_t* s_flash_ops = NULL;

void hal_flash_register_ops(const hal_flash_ops_t* ops) {
    s_flash_ops = ops;
}

const hal_flash_ops_t* hal_flash_get_ops(void) {
    return s_flash_ops;
}
