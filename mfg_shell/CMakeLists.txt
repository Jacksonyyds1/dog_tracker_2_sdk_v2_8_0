# Copyright (c) 2023 Nordic Semiconductor ASA
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

# 第一步移植：注释掉硬件相关配置
#set(DTC_OVERLAY_FILE ./nrf5340dk_nrf5340_cpuapp_mfg.overlay)

# 保留编译警告设置（有助于代码质量）
add_compile_options(-Werror)

# 第一步移植：注释掉复杂的目录配置
#get_filename_component(APPLICATION_PROJECT_DIR
#    ${CMAKE_CURRENT_LIST_DIR}/..
#    ABSOLUTE
#)
#list(APPEND BOARD_ROOT ${APPLICATION_PROJECT_DIR})
#list(APPEND DTS_ROOT ${APPLICATION_PROJECT_DIR})
#message(ADDING BOARD_ROOT="${BOARD_ROOT}")
#message(ADDING DTS_ROOT="${DTS_ROOT}")

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(mfg_shell_simple VERSION 0.1.0)

# 保留核心头文件目录
zephyr_library_include_directories(src/include)

# 第一步：只包含核心源文件，测试基础功能
target_sources(app PRIVATE 
    src/main.c          # 主程序入口
    src/shell.c         # Shell命令系统
    src/utils.c         # 工具函数
    src/board.c       # 板级相关代码，可能需要硬件适配，先注释
)

# 第一步移植：注释掉所有硬件模块依赖
#add_subdirectory(../c_modules/pmic ./build/c_modules/pmic)
#add_subdirectory(src/modem)
#add_subdirectory(src/wifi)
add_subdirectory(../c_modules/watchdog ./build/c_modules/watchdog)
add_subdirectory(src/ble)
#add_subdirectory(../c_modules/imu ./build/c_modules/imu)
#add_subdirectory(../c_modules/json ./build/c_modules/json)
#add_subdirectory(../c_modules/tde ./build/c_modules/tde)
#add_subdirectory(../c_modules/uicr ./build/c_modules/uicr)

# 保留版本管理 - 这部分对移植很有用
add_definitions(-DAPP_VERSION_MAJOR_CMAKE=${PROJECT_VERSION_MAJOR})
add_definitions(-DAPP_VERSION_MINOR_CMAKE=${PROJECT_VERSION_MINOR})
add_definitions(-DAPP_VERSION_PATCH_CMAKE=${PROJECT_VERSION_PATCH})

# Git信息管理 - 保留，有助于调试移植过程
execute_process(
  COMMAND git rev-parse --short=6 HEAD
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  OUTPUT_VARIABLE GIT_HASH
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

execute_process(
  COMMAND git status --porcelain
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  OUTPUT_VARIABLE GIT_DIRTY_STATUS
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(NOT GIT_DIRTY_STATUS STREQUAL "")
  set(GIT_HASH "${GIT_HASH}-dirty")
endif()

add_definitions(-DGIT_HASH_CMAKE=\"${GIT_HASH}\")

# 构建信息 - 保留，有助于移植过程中的版本追踪
execute_process(
  COMMAND hostname
  OUTPUT_VARIABLE BUILD_MACHINE
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

string(TIMESTAMP BUILD_DATE "%Y-%m-%d %H:%M:%S")

add_definitions(-DBUILD_MACHINE_CMAKE=\"${BUILD_MACHINE}\")
add_definitions(-DBUILD_DATE_CMAKE=\"${BUILD_DATE}\")

# 第一步移植完成后的渐进启用指南：
# 1. 先测试基础Shell功能是否正常
# 2. 然后逐个取消注释模块：
#    - 先启用简单模块：add_subdirectory(src/ble)
#    - 再启用复杂模块：add_subdirectory(src/wifi)
#    - 最后启用硬件相关：取消注释DTC_OVERLAY_FILE
# 3. 每启用一个模块，都要相应更新prj.conf配置文件