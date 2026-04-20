idf_component_register(
    SRCS
        "event_bus/event_bus.c"
        "time_mgr/time_mgr.c"
        "file_mgr/file_mgr.c"
        "file_mgr/source/littlefs/lfs.c"
        "file_mgr/source/littlefs/lfs_util.c"
    INCLUDE_DIRS
        "."
        "event_bus"
        "time_mgr"
        "file_mgr"
        "file_mgr/source/littlefs"
    REQUIRES osal library app_hal
)
