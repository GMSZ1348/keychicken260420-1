#ifndef _FILE_MGR_H_
#define _FILE_MGR_H_

#include <stdint.h>
#include <stdbool.h>

// 初始化文件管理器（必须在 app_hal/hal_flash_ops_t 注入�?OSAL 启动后调用）
bool file_mgr_init(void);

// 挂载/格式化文件系�?
bool file_mgr_mount_or_format(void);

// 测试：写入一段数据测�?
bool file_mgr_write_test_file(const char* path, const char* data);

// 测试：读取并打印一段数�?
bool file_mgr_read_test_file(const char* path);

#endif // _FILE_MGR_H_
