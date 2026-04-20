#include "prj_app_temp.h"
#include "event_bus.h"
#include "time_mgr.h"
#include "hal_gpio.h"
#include "sys_log.h"

#define TAG "app_temp"
#define TEMP_ALARM_THRESHOLD 7 // 模拟温度达到 7 度后启动风扇（点灯翻转）

typedef enum {
    STATE_TEMP_IDLE = 0,
    STATE_TEMP_MONITORING,
    STATE_TEMP_ALARM_ACTIVE
} temp_state_t;

static temp_state_t s_state = STATE_TEMP_IDLE;
static int s_virtual_temp = 0;

static void prj_app_temp_event_handler(sys_event_id_t event_id, void* event_data) {
    switch (s_state) {
        case STATE_TEMP_IDLE:
            break; // 只有初始化拉起后才进入监�?

        case STATE_TEMP_MONITORING:
            if (event_id == SYS_EVENT_TEMP_TICK) {
                s_virtual_temp++;
                SYS_LOG_I(TAG, "New Tick. Current Sub-App Virtual Temp: %d C", s_virtual_temp);
                
                // 判断是否超过阈�?
                if (s_virtual_temp >= TEMP_ALARM_THRESHOLD) {
                    SYS_LOG_W(TAG, "Temperature Limit Exceeded! Requesting HAL to trigger alarming LED...");
                    hal_gpio_toggle(0); // 由于我们�?HAL 中没有指定具体哪个引�?硬件层决�?，我们在这里直接通过傀儡接口触�?
                    s_state = STATE_TEMP_ALARM_ACTIVE;
                }
            }
            break;

        case STATE_TEMP_ALARM_ACTIVE:
            if (event_id == SYS_EVENT_TEMP_TICK) {
                s_virtual_temp--; // 启动风扇后温度回�?
                SYS_LOG_I(TAG, "Alarm active. Cooling down... Virtual Temp: %d C", s_virtual_temp);
                
                if (s_virtual_temp <= 2) {
                    SYS_LOG_I(TAG, "Temperature is safe now. Stopping alarm LED.");
                    hal_gpio_toggle(0); // 再次翻转熄灭灯光
                    s_state = STATE_TEMP_MONITORING;
                }
            }
            break;
            
        default:
            break;
    }
}

void prj_app_temp_init(void) {
    s_state = STATE_TEMP_MONITORING;
    s_virtual_temp = 0;
    
    // 初始化点灯用口（调用我们的空心傀儡HAL，解耦了对开发板的依赖）
    hal_gpio_init_output(0);
    
    // 监听属于自己的定时器心跳事件
    event_bus_subscribe(SYS_EVENT_TEMP_TICK, prj_app_temp_event_handler);
    
    // 向系�?Time Mgr 提交一个每 1000ms 的定期请求（当超时后，Time Mgr会自动把 SYS_EVENT_TEMP_TICK 抛掷到总线�?
    time_mgr_timer_start(1000, true, SYS_EVENT_TEMP_TICK);
    
    SYS_LOG_I(TAG, "Prj App (Temperature Mod) Initialized! Clocking every 1s.");
}
