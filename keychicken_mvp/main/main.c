#include <stdbool.h>
#include <stddef.h>

// [1] 系统运行所必须的依�?
#include "os_thread.h"
#include "os_queue.h"
#include "os_timer.h"
#include "event_bus.h"
#include "time_mgr.h"
#include "file_mgr.h"
#include "app_ctrl.h"
#include "sys_log.h"

// [2] 外部引用的平台级注入函数 (只在 main 中出现实体化接轨)
extern void port_esp32_inject_osal(void);
extern void port_esp32_inject_hal(void);
extern void port_esp32_inject_flash(void);

#define TAG "main"

void app_main(void) {
    SYS_LOG_I(TAG, "============================");
    SYS_LOG_I(TAG, "KeyChicken Core MVP Starting");
    SYS_LOG_I(TAG, "============================");

    // --- 步骤 1 (底层依赖注入) ---
    port_esp32_inject_osal();   // FreeRTOS 系统抽象�?
    port_esp32_inject_hal();    // GPIO 硬件控制�?
    port_esp32_inject_flash();  // Flash 读写动作�?

    // --- 步骤 2 (系统核心初始�? ---
    if (!event_bus_init()) {
        SYS_LOG_E(TAG, "Event Bus Init Failed");
        return;
    }
    
    if (!time_mgr_init()) {
        SYS_LOG_E(TAG, "Time Mgr Init Failed");
        return;
    }
    
    if (file_mgr_init()) {
        if (file_mgr_mount_or_format()) {
            // 纯自走演示：读写一段数据代�?FS 正常运转
            file_mgr_write_test_file("test.txt", "MVP_PASS");
            file_mgr_read_test_file("test.txt");
        }
    } else {
        SYS_LOG_E(TAG, "File Mgr Init Failed");
    }

    // --- 步骤 3 (业务启动与系统点�? ---
    // 这个会挂载属于自己的状态机，目前正在等待信�?
    app_ctrl_init();

    SYS_LOG_I(TAG, "All modules loaded. Emitting SYS_EVENT_START...");
    
    // 激活系统的“第一推动力”，向全系统宣告开�?
    event_bus_publish(SYS_EVENT_START, NULL);

    SYS_LOG_I(TAG, "Main Boot Sequence Finished. OS is taking over... ");
}
