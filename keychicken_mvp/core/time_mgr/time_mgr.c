#include "time_mgr.h"
#include "os_timer.h"
#include "os_mutex.h"
#include "event_bus.h"
#include <string.h>

/** @brief 虚拟定时器池的最大容量（视系统复杂度可配） */
#define TIME_MGR_MAX_TIMERS 16
/** @brief 核心滴答引擎的心跳节拍（单位：毫秒） */
#define TIME_MGR_TICK_PERIOD_MS 10

/** @brief 虚拟定时器控制块结构体 */
typedef struct {
    bool     is_active;     /**< 当前定时器是否在活动状态 */
    bool     is_periodic;   /**< 是否为周期触发 */
    uint32_t interval_ms;   /**< 预设的触发周期（毫秒） */
    uint32_t remaining_ms;  /**< 距离下次触发剩余的毫秒数 */
    uint32_t target_event;  /**< 超时后向上抛出的事件 ID */
} virtual_timer_t;

static virtual_timer_t s_timers[TIME_MGR_MAX_TIMERS];
static os_timer_t      s_hw_tick_timer = NULL;
static os_mutex_t      s_timer_mutex = NULL;

/**
 * @brief 硬件滴答引擎/底层定时器回调 (由 OSAL 层软定时器周期性调用)
 */
static void time_mgr_hw_tick_callback(void* arg) {
    (void)arg; // 未使用参数
    
    // 定时回调中必须防止与 App 层争抢定时器池修改权
    if (!os_mutex_take(s_timer_mutex, OS_NO_WAIT)) {
        return; 
    }

    for (int i = 0; i < TIME_MGR_MAX_TIMERS; i++) {
        if (s_timers[i].is_active) {
            
            if (s_timers[i].remaining_ms > TIME_MGR_TICK_PERIOD_MS) {
                s_timers[i].remaining_ms -= TIME_MGR_TICK_PERIOD_MS;
            } else {
                s_timers[i].remaining_ms = 0;
            }

            // 【强制规范】倒计时归零，立刻抛出事件，绝不就地处理具体业务
            if (s_timers[i].remaining_ms == 0) {
                // 向事件总线非阻塞投递
                event_bus_publish(s_timers[i].target_event, NULL);
                
                // 处理重复投递逻辑
                if (s_timers[i].is_periodic) {
                    s_timers[i].remaining_ms = s_timers[i].interval_ms;
                } else {
                    s_timers[i].is_active = false;
                }
            }
        }
    }
    
    os_mutex_give(s_timer_mutex);
}

bool time_mgr_init(void) {
    memset(s_timers, 0, sizeof(s_timers));
    
    s_timer_mutex = os_mutex_create();
    if (s_timer_mutex == NULL) {
        return false;
    }
    
    // 初始化并启动系统底层调度时基（全局只需一个 OS 定时器资源）
    s_hw_tick_timer = os_timer_create(
        "TimeMgrTick", 
        TIME_MGR_TICK_PERIOD_MS, 
        true, 
        time_mgr_hw_tick_callback, 
        NULL
    );
    
    if (s_hw_tick_timer == NULL) {
        return false;
    }
    
    return os_timer_start(s_hw_tick_timer);
}

bool time_mgr_timer_start(uint32_t ms, bool is_periodic, uint32_t target_event) {
    if (ms == 0 || s_timer_mutex == NULL) return false;
    
    os_mutex_take(s_timer_mutex, OS_WAIT_FOREVER);
    
    // 1. 如果该事件已经存在于池中中，直接更新重启周期，防止重入申请
    for (int i = 0; i < TIME_MGR_MAX_TIMERS; i++) {
        if (s_timers[i].is_active && (s_timers[i].target_event == target_event)) {
            s_timers[i].interval_ms = ms;
            s_timers[i].remaining_ms = ms;
            s_timers[i].is_periodic = is_periodic;
            os_mutex_give(s_timer_mutex);
            return true;
        }
    }
    
    // 2. 没找到活跃的对应事件，则寻找空闲坑位新建映射
    for (int i = 0; i < TIME_MGR_MAX_TIMERS; i++) {
        if (!s_timers[i].is_active) {
            s_timers[i].target_event = target_event;
            s_timers[i].interval_ms = ms;
            s_timers[i].remaining_ms = ms;
            s_timers[i].is_periodic = is_periodic;
            s_timers[i].is_active = true;
            os_mutex_give(s_timer_mutex);
            return true;
        }
    }
    
    os_mutex_give(s_timer_mutex);
    return false; // 定时器池爆满
}

bool time_mgr_timer_stop(uint32_t target_event) {
    if (s_timer_mutex == NULL) return false;
    
    bool found = false;
    os_mutex_take(s_timer_mutex, OS_WAIT_FOREVER);
    
    // 撤销该事件超时挂载追踪
    for (int i = 0; i < TIME_MGR_MAX_TIMERS; i++) {
        if (s_timers[i].is_active && (s_timers[i].target_event == target_event)) {
            s_timers[i].is_active = false;
            found = true;
            break;
        }
    }
    
    os_mutex_give(s_timer_mutex);
    return found;
}
// stub
