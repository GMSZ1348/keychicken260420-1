cmake_minimum_required(VERSION 3.16)

# 添加我们自己分层骨架的文件夹，告知 ESP-IDF 它们是“组件”
set(EXTRA_COMPONENT_DIRS osal app_hal core app port/esp library)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(keychicken_mvp)
