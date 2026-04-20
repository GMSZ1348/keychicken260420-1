#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief HAL GPIO 抽象操作接口�?(Ops)
 */
typedef struct {
    void (*init_output)(uint32_t gpio_id);
    void (*set_level)(uint32_t gpio_id, bool level);
    void (*toggle)(uint32_t gpio_id);
} hal_gpio_ops_t;

/**
 * @brief 注册 GPIO 底层实现（依赖注入）
 */
void hal_gpio_register_ops(const hal_gpio_ops_t* ops);

/**
 * @brief 初始化指�?GPIO 为输出模�?
 * @param gpio_id 目标引脚的物�?ID 映射
 */
void hal_gpio_init_output(uint32_t gpio_id);

/**
 * @brief 设置 GPIO 电平
 */
void hal_gpio_set_level(uint32_t gpio_id, bool level);

/**
 * @brief 翻转 GPIO 电平
 */
void hal_gpio_toggle(uint32_t gpio_id);

#endif // HAL_GPIO_H
