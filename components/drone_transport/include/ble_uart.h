/**
 * @file ble_uart.h
 * @brief BLE UART 传输接口。
 *
 * 使用 Nordic UART Service UUID，兼容旧 MicroPython 示例。
 */

#ifndef BLE_UART_H
#define BLE_UART_H

#include "esp_err.h"
#include "drone_transport.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t ble_uart_init(drone_transport_control_cb cb, void *user_ctx);
esp_err_t ble_uart_send_state(const drone_state_t *state);
esp_err_t ble_uart_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* BLE_UART_H */
