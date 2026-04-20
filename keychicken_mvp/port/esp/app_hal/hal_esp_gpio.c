#include "hal_gpio.h"
#include "driver/gpio.h"
#include "sys_log.h"

#define TAG "HAL_ESP_GPIO"

static void esp_gpio_init_output(uint32_t gpio_id) {
    gpio_num_t pin = (gpio_num_t)gpio_id;
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT_OUTPUT); // 设置为输入输出，方便我们�?read 电平�?toggle
    SYS_LOG_I(TAG, "Configured GPIO %d as output.", gpio_id);
}

static void esp_gpio_set_level(uint32_t gpio_id, bool level) {
    gpio_set_level((gpio_num_t)gpio_id, level ? 1 : 0);
}

static void esp_gpio_toggle(uint32_t gpio_id) {
    gpio_num_t pin = (gpio_num_t)gpio_id;
    int current_level = gpio_get_level(pin);
    gpio_set_level(pin, !current_level);
}

static const hal_gpio_ops_t s_esp_gpio_ops = {
    .init_output = esp_gpio_init_output,
    .set_level = esp_gpio_set_level,
    .toggle = esp_gpio_toggle
};

/* ================== GLOBAL INJECTION ================== */
void port_esp32_inject_hal(void) {
    hal_gpio_register_ops(&s_esp_gpio_ops);
    SYS_LOG_I(TAG, "HAL GPIO ops injected.");
}
