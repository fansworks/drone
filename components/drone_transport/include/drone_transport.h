/**
 * @file drone_transport.h
 * @brief 传输层统一接口。
 *
 * 上层只关心“收到控制包”和“发送状态包”，不感知 WiFi 或 BLE 细节。
 */

#ifndef DRONE_TRANSPORT_H
#define DRONE_TRANSPORT_H

#include "esp_err.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief 控制包接收回调。 */
typedef void (*drone_transport_control_cb)(const drone_control_t *control, void *user_ctx);

/**
 * @brief 初始化并启动所有可用链路。
 *
 * @param cb 控制包回调。
 * @param user_ctx 回调上下文。
 * @return 至少一条链路启动成功时返回 ESP_OK；全部失败返回 ESP_FAIL。
 */
esp_err_t drone_transport_init(drone_transport_control_cb cb, void *user_ctx);

/** @brief 向所有已连接链路广播状态包。 */
esp_err_t drone_transport_send_state(const drone_state_t *state);

/** @brief 停止传输链路。 */
esp_err_t drone_transport_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* DRONE_TRANSPORT_H */
