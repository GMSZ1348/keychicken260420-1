#include "hal_gpio.h"
#include <stddef.h>

static const hal_gpio_ops_t* s_ops = NULL;

void hal_gpio_register_ops(const hal_gpio_ops_t* ops) { 
    s_ops = ops; 
}

void hal_gpio_init_output(uint32_t gpio_id) {
    if (s_ops && s_ops->init_output) {
        s_ops->init_output(gpio_id);
    }
}

void hal_gpio_set_level(uint32_t gpio_id, bool level) {
    if (s_ops && s_ops->set_level) {
        s_ops->set_level(gpio_id, level);
    }
}

void hal_gpio_toggle(uint32_t gpio_id) {
    if (s_ops && s_ops->toggle) {
        s_ops->toggle(gpio_id);
    }
}
