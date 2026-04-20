#include "hal_flash.h"
#include "sys_log.h"
#include "esp_partition.h"

#define TAG "esp_flash"
#define LFS_PARTITION_LABEL "storage"

static const esp_partition_t* s_partition = NULL;

static int esp_flash_read(uint32_t block, uint32_t off, void *buffer, uint32_t size) {
    if (!s_partition) return -1;
    uint32_t physical_addr = (block * 4096) + off;
    esp_err_t err = esp_partition_read(s_partition, physical_addr, buffer, size);
    return (err == ESP_OK) ? 0 : -1;
}

static int esp_flash_prog(uint32_t block, uint32_t off, const void *buffer, uint32_t size) {
    if (!s_partition) return -1;
    uint32_t physical_addr = (block * 4096) + off;
    esp_err_t err = esp_partition_write(s_partition, physical_addr, buffer, size);
    return (err == ESP_OK) ? 0 : -1;
}

static int esp_flash_erase(uint32_t block) {
    if (!s_partition) return -1;
    uint32_t physical_addr = (block * 4096);
    esp_err_t err = esp_partition_erase_range(s_partition, physical_addr, 4096);
    return (err == ESP_OK) ? 0 : -1;
}

static int esp_flash_sync(void) {
    return 0; // ESP-IDF raw flash ops are generally synchronous
}

static const hal_flash_ops_t s_esp32_flash_ops = {
    .read  = esp_flash_read,
    .prog  = esp_flash_prog,
    .erase = esp_flash_erase,
    .sync  = esp_flash_sync
};

void port_esp32_inject_flash(void) {
    // 优先尝试�?FAT 类型的数据区，如果没有就�?Any 的，因为 LittleFS 不需要用 esp-idf 的自�?VFS 挂载
    s_partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_FAT, LFS_PARTITION_LABEL);
    if (!s_partition) {
        s_partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_ANY, LFS_PARTITION_LABEL);
    }
    
    if (!s_partition) {
        SYS_LOG_E(TAG, "Cannot find partition '%s'", LFS_PARTITION_LABEL);
        return;
    }
    
    SYS_LOG_I(TAG, "Found partition '%s', injecting flash OPS", LFS_PARTITION_LABEL);
    hal_flash_register_ops(&s_esp32_flash_ops);
}
