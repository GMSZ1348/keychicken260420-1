idf_component_register(
    SRCS
        "osal/osal_freertos.c"
        "app_hal/hal_esp_gpio.c"
        "app_hal/hal_esp_flash.c"
    INCLUDE_DIRS
        "."
    REQUIRES osal app_hal core library esp_partition driver
)
