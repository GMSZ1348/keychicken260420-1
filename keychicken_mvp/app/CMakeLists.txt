idf_component_register(
    SRCS
        "app_ctrl/app_ctrl.c"
        "prj_app_temp/prj_app_temp.c"
    INCLUDE_DIRS
        "app_ctrl"
        "prj_app_temp"
    REQUIRES core library osal app_hal
)
