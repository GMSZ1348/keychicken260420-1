#include "app_ctrl.h"
#include "event_bus.h"
#include "sys_log.h"
#include "time_mgr.h"
#include "cli.h" 

#define TAG "app_ctrl"

static app_ctrl_state_t s_current_state = CTRL_STATE_POWER_ON;

// 预声明外部项目的初始化函数
extern void prj_app_temp_init(void);

// ---- 在本文件内部分散注册测试后门 ----
static int cmd_test_ctrl_state(int argc, char **argv) {
    SYS_LOG_I(TAG, "Current Ctrl state is: %d", s_current_state);        
    return 0; // 成功
}
CLI_EXPORT_CMD(test_ctrl_state, cmd_test_ctrl_state, "Print current app_ctrl status");

/**
 * @brief 主控状态机的统一事件处理枢纽
 */
static void app_ctrl_event_handler(sys_event_id_t event_id, void* event_data) { 
    switch (s_current_state) {
        case CTRL_STATE_POWER_ON:
            if (event_id == SYS_EVENT_START) {
                SYS_LOG_I(TAG, "Received SYS_EVENT_START! System is transitioning to WORKING status.");
                
                // --- 唤醒所有下属子业务 ---
                SYS_LOG_I(TAG, "Awaking sub-applications...");
                prj_app_temp_init(); // 唤醒温控点灯模拟业务
                
                s_current_state = CTRL_STATE_WORKING;
            }
            else if (event_id == SYS_EVENT_CMD_START_NET) {
                SYS_LOG_I(TAG, "Self-test passed. Starting Network..."); 
                s_current_state = CTRL_STATE_WAIT_NET;
            }
            else if(event_id == SYS_EVENT_TIMER_MGR_TEST) {
                SYS_LOG_I(TAG, "Received Timer Test Event in POWER_ON state.");
            }
            break;

        case CTRL_STATE_WAIT_NET:
            if (event_id == SYS_EVENT_NET_READY) {
                SYS_LOG_I(TAG, "Network is Ready! Transitioning to WORKING state.");
                s_current_state = CTRL_STATE_WORKING;
            } else if (event_id == SYS_EVENT_NET_ERROR) {
                SYS_LOG_E(TAG, "Network Error! Transitioning to ERROR state.");
                s_current_state = CTRL_STATE_ERROR;
            }
            break;

        case CTRL_STATE_WORKING:
            if (event_id == SYS_EVENT_NET_ERROR) {
                SYS_LOG_W(TAG, "Lost Network during work. Falling back to WAIT_NET.");
                s_current_state = CTRL_STATE_WAIT_NET;
            }
            break;

        case CTRL_STATE_ERROR:
            // 错误状态的处理逻辑...
            break;

        default:
            break;
    }
}

void app_ctrl_init(void) {
    s_current_state = CTRL_STATE_POWER_ON;
    if(time_mgr_init()!= true)
    {
        SYS_LOG_E(TAG, "Failed to initialize Time Manager!");
    }
    
    SYS_LOG_I(TAG, "Initialized. Current state: POWER_ON");

    // 监听全系统的发车指令
    event_bus_subscribe(SYS_EVENT_START, app_ctrl_event_handler);
    event_bus_subscribe(SYS_EVENT_CMD_START_NET, app_ctrl_event_handler);       
    event_bus_subscribe(SYS_EVENT_NET_READY, app_ctrl_event_handler);
    event_bus_subscribe(SYS_EVENT_NET_ERROR, app_ctrl_event_handler);
    event_bus_subscribe(SYS_EVENT_TIMER_MGR_TEST, app_ctrl_event_handler);      

    time_mgr_timer_start(5000, false, SYS_EVENT_TIMER_MGR_TEST); 
    
    SYS_LOG_I(TAG, "A 5s alarm was set.");
    SYS_LOG_I(TAG, "App Ctrl Manager Initialized. State: POWER_ON. Waiting for SYS_EVENT_START...");
}

app_ctrl_state_t app_ctrl_get_state(void) {
    return s_current_state;
}
