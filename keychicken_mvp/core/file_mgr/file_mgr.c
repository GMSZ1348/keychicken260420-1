#include "file_mgr.h"
#include "hal_flash.h"
#include "sys_log.h"
#include "os_mutex.h"
#include "source/littlefs/lfs.h" // LittleFs header
#include <string.h>

#define TAG "file_mgr"

#define LFS_BLOCK_SIZE     4096
#define LFS_BLOCK_COUNT    128   
#define LFS_CACHE_SIZE     128
#define LFS_LOOKAHEAD_SIZE 128
#define LFS_BLOCK_CYCLES   500

static lfs_t s_lfs;
static struct lfs_config s_cfg;
static bool s_is_mounted = false;
static os_mutex_t s_fs_mutex = NULL;

static int _lfs_read(const struct lfs_config *c, lfs_block_t block, lfs_off_t off, void *buffer, lfs_size_t size) {
    const hal_flash_ops_t* hw = hal_flash_get_ops();
    if (!hw || !hw->read) return LFS_ERR_IO;
    return hw->read(block, off, buffer, size) == 0 ? LFS_ERR_OK : LFS_ERR_IO;
}

static int _lfs_prog(const struct lfs_config *c, lfs_block_t block, lfs_off_t off, const void *buffer, lfs_size_t size) {
    const hal_flash_ops_t* hw = hal_flash_get_ops();
    if (!hw || !hw->prog) return LFS_ERR_IO;
    return hw->prog(block, off, buffer, size) == 0 ? LFS_ERR_OK : LFS_ERR_IO;
}

static int _lfs_erase(const struct lfs_config *c, lfs_block_t block) {
    const hal_flash_ops_t* hw = hal_flash_get_ops();
    if (!hw || !hw->erase) return LFS_ERR_IO;
    return hw->erase(block) == 0 ? LFS_ERR_OK : LFS_ERR_IO;
}

static int _lfs_sync(const struct lfs_config *c) {
    const hal_flash_ops_t* hw = hal_flash_get_ops();
    if (!hw || !hw->sync) return LFS_ERR_OK;
    return hw->sync() == 0 ? LFS_ERR_OK : LFS_ERR_IO;
}

bool file_mgr_init(void) {
    if (s_fs_mutex != NULL) return true;
    
    s_fs_mutex = os_mutex_create();
    if (!s_fs_mutex) {
        SYS_LOG_E(TAG, "Failed to create file system mutex");
        return false;
    }
    
    memset(&s_cfg, 0, sizeof(s_cfg));
    s_cfg.read  = _lfs_read;
    s_cfg.prog  = _lfs_prog;
    s_cfg.erase = _lfs_erase;
    s_cfg.sync  = _lfs_sync;
    
    s_cfg.read_size = 16;
    s_cfg.prog_size = 16;
    s_cfg.block_size = LFS_BLOCK_SIZE;
    s_cfg.block_count = LFS_BLOCK_COUNT;
    s_cfg.cache_size = LFS_CACHE_SIZE;
    s_cfg.lookahead_size = LFS_LOOKAHEAD_SIZE;
    s_cfg.block_cycles = LFS_BLOCK_CYCLES;

    SYS_LOG_I(TAG, "File Manager initialized (LittleFS logic prepared)");
    return true;
}

bool file_mgr_mount_or_format(void) {
    if (s_fs_mutex == NULL) return false;
    os_mutex_take(s_fs_mutex, OS_WAIT_FOREVER);
    
    int err = lfs_mount(&s_lfs, &s_cfg);
    if (err) {
        SYS_LOG_W(TAG, "Mount failed, error %d. Formatting...", err);
        err = lfs_format(&s_lfs, &s_cfg);
        if (err) {
            SYS_LOG_E(TAG, "Format failed, error %d", err);
            os_mutex_give(s_fs_mutex);
            return false;
        }
        err = lfs_mount(&s_lfs, &s_cfg);
        if (err) {
            SYS_LOG_E(TAG, "Mount after format failed, error %d", err);
            os_mutex_give(s_fs_mutex);
            return false;
        }
    }
    
    s_is_mounted = true;
    SYS_LOG_I(TAG, "LittleFS successfully mounted!");
    os_mutex_give(s_fs_mutex);
    return true;
}

bool file_mgr_write_test_file(const char* path, const char* data) {
    if (!s_is_mounted || s_fs_mutex == NULL) return false;
    os_mutex_take(s_fs_mutex, OS_WAIT_FOREVER);
    
    lfs_file_t file;
    int err = lfs_file_open(&s_lfs, &file, path, LFS_O_CREAT | LFS_O_WRONLY | LFS_O_TRUNC);
    if (err < 0) {
        SYS_LOG_E(TAG, "Failed to open file for write: %s", path);
        os_mutex_give(s_fs_mutex);
        return false;
    }
    
    int len = strlen(data);
    lfs_file_write(&s_lfs, &file, data, len);
    lfs_file_close(&s_lfs, &file);
    
    SYS_LOG_I(TAG, "Wrote test data to %s", path);
    os_mutex_give(s_fs_mutex);
    return true;
}

bool file_mgr_read_test_file(const char* path) {
    if (!s_is_mounted || s_fs_mutex == NULL) return false;
    os_mutex_take(s_fs_mutex, OS_WAIT_FOREVER);
    
    lfs_file_t file;
    int err = lfs_file_open(&s_lfs, &file, path, LFS_O_RDONLY);
    if (err < 0) {
        SYS_LOG_E(TAG, "Failed to open file for read: %s (err: %d)", path, err);
        os_mutex_give(s_fs_mutex);
        return false;
    }
    
    char buf[128] = {0};
    int read_len = lfs_file_read(&s_lfs, &file, buf, sizeof(buf)-1);
    lfs_file_close(&s_lfs, &file);
    
    if (read_len >= 0) {
        buf[read_len] = '\0';
        SYS_LOG_I(TAG, "Read from %s => [%s]", path, buf);
    } else {
        SYS_LOG_E(TAG, "Error reading from %s", path);
    }
    
    os_mutex_give(s_fs_mutex);
    return read_len >= 0;
}
