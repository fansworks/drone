/**
 * @file wifi_udp.h
 * @brief WiFi AP 与 UDP 传输接口。
 */

#ifndef WIFI_UDP_H
#define WIFI_UDP_H

#include "esp_err.h"
#include "drone_transport.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t wifi_udp_init(drone_transport_control_cb cb, void *user_ctx);
esp_err_t wifi_udp_send_state(const drone_state_t *state);
esp_err_t wifi_udp_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* WIFI_UDP_H */
