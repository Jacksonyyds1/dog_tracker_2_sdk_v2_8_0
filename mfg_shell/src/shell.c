#include <zephyr/logging/log.h>
#include <zephyr/shell/shell.h>
#include <stdlib.h>
#include <stdio.h>
#include <zephyr/sys/reboot.h>
#include "app_version.h"

LOG_MODULE_REGISTER(shell_module, LOG_LEVEL_DBG);

// 最简单的测试命令
static int test_cmd(const struct shell *sh, size_t argc, char **argv)
{
    shell_print(sh, "TEST COMMAND WORKS!");
    shell_print(sh, "TEST COMMAND CALLED FROM SHELL\n");  // 双重确认
    return 0;
}

// 简化的version命令
static int version_cmd(const struct shell *sh, size_t argc, char **argv)
{
    shell_print(sh, "Version: %d.%d.%d (%s)", 
                APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH, GIT_HASH);
    return 0;
}

// 最基础的命令注册
SHELL_CMD_REGISTER(test, NULL, "Test command", test_cmd);
SHELL_CMD_REGISTER(ver, NULL, "Version info", version_cmd);