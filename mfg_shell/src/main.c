/**
 * @file main.c
 * @brief 简化版mfg_shell - 强制Shell初始化版本
 */

#include <stdlib.h>
#include <zephyr/sys/printk.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/shell/shell.h>  // 添加Shell头文件

#include "ble.h"
// 第一步移植：只保留版本信息
#include "app_version.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_DBG);

#define SLEEP_TIME_MS 1000

////////////////////////////////////////////////////////////////////////////////////
//
// 简化版设备初始化
//
bool initDevices()
{
    LOG_INF("=== Simplified device initialization begins ===");
    // BLE初始化
    int ret = ble_init();
    if (ret != 0) {
        LOG_ERR("BLE initialization failed: %d", ret);
        return false;  // 或者选择继续运行
    } else {
        LOG_INF("BLE initialized successfully");
    }
    LOG_INF("=== Simplified device initialization completed ===");
    return true;
}

/**
 * 简化版nRF9160启用函数
 */
int enable_nrf9160()
{
    LOG_INF("Simplified nRF9160 simulation startup");
    return 0;
}

////////////////////////////////////////////////////////////////////////////////////
//
// 简化版主函数
//
int main(void)
{
    LOG_INF("=== mfg_shell simplified version startup ===");
    
    // 基础设备初始化
    if (!initDevices()) {
        LOG_ERR("Device initialization failed!");
        return -1;
    }

    // 版本信息打印
    LOG_INF("App version %d.%d.%d (%s)", 
           APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH, GIT_HASH);
    LOG_INF("Built on %s by %s", DBUILD_DATE, DBUILD_MACHINE);
    
    // 也在串口打印，确保能看到
    printk("\n=== mfg_shell simplified version information ===\n");
    printk("Version: %d.%d.%d (%s)\n", 
           APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH, GIT_HASH);
    printk("Built: %s by %s\n", DBUILD_DATE, DBUILD_MACHINE);
    printk("Shell should be usable, try entering the help command\n");
    printk("===============================\n");

    // 给Shell系统一些时间初始化
    k_msleep(100);
    
    LOG_INF("Entering main loop, Shell functionality should be usable...");

    // 简化的主循环
    while (1) {
        k_msleep(SLEEP_TIME_MS);
        
        // 添加心跳日志，证明系统在运行
        static int heartbeat_counter = 0;
        heartbeat_counter++;
        if (heartbeat_counter % 10 == 0) {  // 每10秒打印一次
            LOG_DBG("System heartbeat #%d - Shell should be usable", heartbeat_counter);
        }
    }
    
    return 0;
}