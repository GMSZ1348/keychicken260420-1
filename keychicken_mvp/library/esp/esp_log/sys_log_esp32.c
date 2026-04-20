#include "sys_log.h"
#include "esp_log.h"
#include <stdarg.h>

#define ANSI_COLOR_E "\033[0;31m" // Red
#define ANSI_COLOR_W "\033[0;33m" // Yellow
#define ANSI_COLOR_I "\033[0;32m" // Green
#define ANSI_COLOR_D "\033[0m"    // Default
#define ANSI_COLOR_RESET "\033[0m"

void sys_log_output(sys_log_level_t level, const char* tag, const char* format, ...) {
    esp_log_level_t esp_lvl;
    const char* color = ANSI_COLOR_D;
    const char* letter = "I";

    // 1. 转为ESP32原厂Level并配置颜色和前缀字母
    switch(level) {
        case SYS_LOG_LEVEL_DEBUG: esp_lvl = ESP_LOG_DEBUG; color = ANSI_COLOR_D; letter = "D"; break;
        case SYS_LOG_LEVEL_INFO:  esp_lvl = ESP_LOG_INFO;  color = ANSI_COLOR_I; letter = "I"; break;
        case SYS_LOG_LEVEL_WARN:  esp_lvl = ESP_LOG_WARN;  color = ANSI_COLOR_W; letter = "W"; break;
        case SYS_LOG_LEVEL_ERROR: esp_lvl = ESP_LOG_ERROR; color = ANSI_COLOR_E; letter = "E"; break;
        default: return; // SYS_LOG_LEVEL_NONE 或未定义
    }

    // 2. 打印头部：颜色、标识符、时间戳、标签
    esp_log_write(esp_lvl, tag, "%s%s (%lu) %s: ", color, letter, esp_log_timestamp(), tag);

    // 3. 打印用户的具体业务内容
    va_list args;
    va_start(args, format);
    esp_log_writev(esp_lvl, tag, format, args);
    va_end(args);

    // 4. 重置颜色并严格换行
    esp_log_write(esp_lvl, tag, "%s\n", ANSI_COLOR_RESET);
}
