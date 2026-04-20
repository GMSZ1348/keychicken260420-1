#ifndef APP_CTRL_H
#define APP_CTRL_H

#include <stdbool.h>

/**
 * @brief 系统主控状态机枚举 (Master State Machine)
 */
typedef enum {
    CTRL_STATE_POWER_ON = 0, // 开机待命态
    CTRL_STATE_WAIT_NET,     // 等待网络态
    CTRL_STATE_WORKING,      // 全局就绪工作态
    CTRL_STATE_ERROR,        // 错误异常态
} app_ctrl_state_t;

/**
 * @brief 初始化主控模块
 */
void app_ctrl_init(void);

/**
 * @brief 获取当前主控状态
 */
app_ctrl_state_t app_ctrl_get_state(void);

#endif // APP_CTRL_H
