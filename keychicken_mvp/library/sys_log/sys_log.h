#ifndef SYS_LOG_H
#define SYS_LOG_H

#include <stdint.h>

/* 定义跨平台统一的日志级�?*/
typedef enum {
    SYS_LOG_LEVEL_DEBUG = 0,
    SYS_LOG_LEVEL_INFO,
    SYS_LOG_LEVEL_WARN,
    SYS_LOG_LEVEL_ERROR,
    SYS_LOG_LEVEL_NONE
} sys_log_level_t;

/* 暴露统一的输出入�?*/
void sys_log_output(sys_log_level_t level, const char* tag, const char* fmt, ...);

/* 定义核心机和App统一调用的宏 (绝不允许包含 printf �?ESP_LOGI) */
#define SYS_LOG_D(tag, fmt, ...) sys_log_output(SYS_LOG_LEVEL_DEBUG, tag, fmt, ##__VA_ARGS__)
#define SYS_LOG_I(tag, fmt, ...) sys_log_output(SYS_LOG_LEVEL_INFO,  tag, fmt, ##__VA_ARGS__)
#define SYS_LOG_W(tag, fmt, ...) sys_log_output(SYS_LOG_LEVEL_WARN,  tag, fmt, ##__VA_ARGS__)
#define SYS_LOG_E(tag, fmt, ...) sys_log_output(SYS_LOG_LEVEL_ERROR, tag, fmt, ##__VA_ARGS__)

#endif // SYS_LOG_H
