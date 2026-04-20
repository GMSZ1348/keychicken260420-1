#ifndef TIME_MGR_H
#define TIME_MGR_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup TIME_MGR 时间管理器 (Time Manager)
 * @brief 核心层系统时基调度引擎。
 * 
 * 统一管理所有的应用层定时需求，通过转换为系统事件（EventBus）实现
 * 异步非阻塞的节拍投递，杜绝任何回调中夹杂业务逻辑。
 * @{
 */

/**
 * @brief 初始化系统时间管理器。
 * 
 * 分配内部虚拟定时器池，并启动依赖于 OSAL 层的底层物理/系统心跳滴答定时器。
 * 
 * @retval true  初始化成功。
 * @retval false 初始化失败。
 */
bool time_mgr_init(void);

/**
 * @brief 启动或重置一个软定时器（软闹钟）。
 * 
 * App 业务层通过此接口向系统预约一个未来的超时事件。当指定的时间到达时，
 * Time Manager 将直接把 `target_event` 投递给事件总线。
 * 如果对应的 target_event 已经在计时中，调用此函数将覆盖并重新开始计时。
 * 
 * @param[in] ms           倒计时的目标时长（单位：毫秒）。不可为 0。
 * @param[in] is_periodic  true 为周期性触发，false 为单次超时后自动停止。
 * @param[in] target_event 时间到达时必须抛出的目标事件（Event ID）。
 * 
 * @retval true  成功加入管理队列或成功刷新重置计时。
 * @retval false 失败（定时器池已满或参数不合法）。
 */
bool time_mgr_timer_start(uint32_t ms, bool is_periodic, uint32_t target_event);

/**
 * @brief 提前停止指定的延时软闹钟。
 * 
 * 如果不需要该事件继续触发（例如状态机已经流转完毕或网络已经成功连上），
 * 调用此接口移除该事件的超时跟踪。
 * 
 * @param[in] target_event 要被停止触发的目标事件 ID。
 * 
 * @retval true  成功找到并停用对应的定时器。
 * @retval false 队列中不存在该事件对应的活跃定时器。
 */
bool time_mgr_timer_stop(uint32_t target_event);

/** @} */

#endif // TIME_MGR_H
// stub
