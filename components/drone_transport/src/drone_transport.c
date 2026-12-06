/**
 * @file drone_transport.c
 * @brief 传输层统一分发实现。
 *
 * 只要 WiFi UDP 或 BLE UART 至少一条链路可用，传输层即视为初始化成功。
 */

#include "esp_log.h"

#include "ble_uart.h"
#include "drone_protocol.h"
#include "drone_transport.h"
#include "wifi_udp.h"

static const char *TAG = "drone_transport";
static bool s_wifi_ready = false;
static bool s_ble_ready = false;

esp_err_t drone_transport_init(drone_transport_control_cb cb, void *user_ctx)
{
    esp_err_t wifi_err = wifi_udp_init(cb, user_ctx);
    esp_err_t ble_err = ble_uart_init(cb, user_ctx);

    s_wifi_ready = (wifi_err == ESP_OK);
    s_ble_ready = (ble_err == ESP_OK);

    if (!s_wifi_ready) {
        ESP_LOGW(TAG, "WiFi UDP 链路不可用: 0x%X", wifi_err);
    }
    if (!s_ble_ready) {
        ESP_LOGW(TAG, "BLE UART 链路不可用: 0x%X", ble_err);
    }
    if (!s_wifi_ready && !s_ble_ready) {
        return ESP_FAIL;
    }
    return ESP_OK;
}

esp_err_t drone_transport_send_state(const drone_state_t *state)
{
    uint8_t packet[DRONE_STATE_PACKET_SIZE] = {0};
    size_t out_len = 0;

    esp_err_t err = drone_protocol_encode_state(state, packet, sizeof(packet), &out_len);
    if (err != ESP_OK) {
        return err;
    }

    /* 两条链路互不依赖：一条失败不影响另一条。 */
    if (s_wifi_ready) {
        (void)wifi_udp_send_state(state);
    }
    if (s_ble_ready) {
        (void)ble_uart_send_state(state);
    }
    (void)out_len;
    return ESP_OK;
}

esp_err_t drone_transport_deinit(void)
{
    if (s_wifi_ready) {
        (void)wifi_udp_deinit();
    }
    if (s_ble_ready) {
        (void)ble_uart_deinit();
    }
    s_wifi_ready = false;
    s_ble_ready = false;
    return ESP_OK;
}
