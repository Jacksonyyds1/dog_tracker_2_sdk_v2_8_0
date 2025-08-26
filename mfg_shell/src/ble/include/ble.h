#ifndef BLE_H
#define BLE_H

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>

// BLE初始化和控制函数
int ble_init(void);
int ble_advertise(int timeout_sec);
int ble_disconnect(void);
int ble_shutdown(void);
char *ble_get_local_name(void);

#endif /* BLE_H */