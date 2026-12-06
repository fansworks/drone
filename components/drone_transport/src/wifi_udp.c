/**
 * @file wifi_udp.c
 * @brief WiFi AP 与 UDP 传输实现。
 *
 * 与旧示例保持一致：AP 名称 pyDrone，无密码，UDP 端口 2390。
 * 阶段一不接真机验证，网络参数以静态迁移默认值提供。
 */

#include <string.h>

#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/sockets.h"

#include "drone_protocol.h"
#include "wifi_udp.h"

static const char *TAG = "wifi_udp";

#define WIFI_UDP_MAX_RECV (128)
#define WIFI_UDP_TASK_STACK (4096)

static int s_sock = -1;
static struct sockaddr_in s_peer;
static bool s_peer_ready = false;
static TaskHandle_t s_task = NULL;
static drone_transport_control_cb s_control_cb = NULL;
static void *s_user_ctx = NULL;

/** 初始化 WiFi AP 模式。 */
static esp_err_t wifi_ap_init(void)
{
    wifi_ap_config_t ap = {0};

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_err_t err = esp_wifi_init(&cfg);
    if (err != ESP_OK) {
        return err;
    }

    err = esp_wifi_set_mode(WIFI_MODE_AP);
    if (err != ESP_OK) {
        return err;
    }

    ap.ssid_len = (uint8_t)strnlen(CONFIG_DRONE_WIFI_AP_SSID, sizeof(ap.ssid));
    memcpy(ap.ssid, CONFIG_DRONE_WIFI_AP_SSID, ap.ssid_len);
    ap.password[0] = '\0';
    ap.channel = 1;
    ap.authmode = WIFI_AUTH_OPEN;
    ap.max_connection = 4;
    ap.beacon_interval = 100;

    err = esp_wifi_set_config(WIFI_IF_AP, &ap);
    if (err != ESP_OK) {
        return err;
    }
    return esp_wifi_start();
}

/** UDP 接收任务：解码控制包并回调飞控核心。 */
static void wifi_udp_task(void *arg)
{
    uint8_t buffer[WIFI_UDP_MAX_RECV] = {0};
    (void)arg;

    while (true) {
        struct sockaddr_in remote;
        socklen_t remote_len = sizeof(remote);
        int len = recvfrom(s_sock, buffer, sizeof(buffer), 0, (struct sockaddr *)&remote,
                           &remote_len);
        if (len <= 0) {
            continue;
        }

        if (!s_peer_ready) {
            s_peer = remote;
            s_peer_ready = true;
            ESP_LOGI(TAG, "已记录对端地址");
        }

        if (len >= (int)DRONE_CONTROL_PACKET_SIZE && s_control_cb != NULL) {
            drone_control_t control = {0};
            if (drone_protocol_decode_control(buffer, (size_t)len, &control) == ESP_OK) {
                s_control_cb(&control, s_user_ctx);
            }
        }
    }
}

esp_err_t wifi_udp_init(drone_transport_control_cb cb, void *user_ctx)
{
    struct sockaddr_in addr = {0};
    int opt = 1;

    if (cb == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t err = wifi_ap_init();
    if (err != ESP_OK) {
        return err;
    }

    s_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (s_sock < 0) {
        return ESP_FAIL;
    }
    (void)setsockopt(s_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(CONFIG_DRONE_WIFI_UDP_PORT);
    err = bind(s_sock, (struct sockaddr *)&addr, sizeof(addr));
    if (err != 0) {
        (void)close(s_sock);
        s_sock = -1;
        return ESP_FAIL;
    }

    s_control_cb = cb;
    s_user_ctx = user_ctx;
    xTaskCreate(wifi_udp_task, "wifi_udp", WIFI_UDP_TASK_STACK, NULL, 3, &s_task);
    ESP_LOGI(TAG, "UDP 监听端口 %d", CONFIG_DRONE_WIFI_UDP_PORT);
    return ESP_OK;
}

esp_err_t wifi_udp_send_state(const drone_state_t *state)
{
    uint8_t packet[DRONE_STATE_PACKET_SIZE] = {0};
    size_t out_len = 0;

    if (state == NULL || s_sock < 0 || !s_peer_ready) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t err = drone_protocol_encode_state(state, packet, sizeof(packet), &out_len);
    if (err != ESP_OK) {
        return err;
    }

    (void)sendto(s_sock, packet, out_len, 0, (struct sockaddr *)&s_peer, sizeof(s_peer));
    return ESP_OK;
}

esp_err_t wifi_udp_deinit(void)
{
    if (s_task != NULL) {
        vTaskDelete(s_task);
        s_task = NULL;
    }
    if (s_sock >= 0) {
        (void)close(s_sock);
        s_sock = -1;
    }
    s_peer_ready = false;
    s_control_cb = NULL;
    s_user_ctx = NULL;
    return ESP_OK;
}
