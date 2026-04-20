#ifndef EVENT_BUS_H
#define EVENT_BUS_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 全局系统事件枚举定义
 * @note 所有的跨模块事件都在此统一定义
 */
typedef enum {
    SYS_EVENT_START = 0,         // 系统大门启动事件 (第一推动力)
    SYS_EVENT_TEMP_TICK,         // 温控模拟周期的心跳事件
    SYS_EVENT_CMD_START_NET,     // 预留网络事件
    SYS_EVENT_HAL_WIFI_GOT_IP,
    SYS_EVENT_NET_TIMEOUT,
    SYS_EVENT_NET_READY,
    SYS_EVENT_NET_ERROR,
    SYS_EVENT_TIMER_MGR_TEST,    // 回环测试预留
    SYS_EVENT_MAX                // 事件总数标记
} sys_event_id_t;

/**
 * @brief 事件处理回调函数指针类型
 */
typedef void (*event_handler_t)(sys_event_id_t event_id, void* event_data);

/**
 * @brief 初始化事件总线 (创建分发队列和调度线程)
 */
bool event_bus_init(void);

/**
 * @brief 订阅指定事件
 * @param event_id 要订阅的事件ID
 * @param handler 对应的处理回调函数
 * @return true 订阅成功, false 订阅失败(如超出最大订阅数)
 */
bool event_bus_subscribe(sys_event_id_t event_id, event_handler_t handler);

/**
 * @brief 向总线发布事件 (异步非阻塞)
 * @param event_id 发布的事件ID
 * @param event_data 附带的数据指针(需要注意生命周期)
 * @return true 投递队列成功, false 投递失败(被丢弃)
 */
bool event_bus_publish(sys_event_id_t event_id, void* event_data);

#endif // EVENT_BUS_H
