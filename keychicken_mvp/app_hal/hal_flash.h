#ifndef HAL_FLASH_H
#define HAL_FLASH_H

#include <stdint.h>
#include <stdbool.h>

// --- 定义硬件抽象层：Flash的物理行为契�?---

typedef struct {
    int (*read)(uint32_t block, uint32_t off, void *buffer, uint32_t size);
    int (*prog)(uint32_t block, uint32_t off, const void *buffer, uint32_t size);
    int (*erase)(uint32_t block);
    int (*sync)(void);
} hal_flash_ops_t;

// 注册底层的物理Flash操作组合
void hal_flash_register_ops(const hal_flash_ops_t* ops);

// 获取已注册的物理Flash操作组合 (�?file_mgr 填充 LittleFS 配置)
const hal_flash_ops_t* hal_flash_get_ops(void);

#endif // HAL_FLASH_H
