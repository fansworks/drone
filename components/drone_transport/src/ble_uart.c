/**
 * @file ble_uart.c
 * @brief NimBLE UART 传输实现。
 *
 * 使用 Nordic UART Service UUID，兼容旧 MicroPython 示例的 GATT 结构。
 * 广播名为 Kconfig 配置的 pyDrone。阶段一不做真机验证。
 */

#include <string.h>

#include "esp_log.h"
#include "esp_nimble_hci.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "host/ble_gap.h"
#include "host/ble_hs.h"
#include "host/ble_uuid.h"
#include "nimble/ble.h"
#include "nimble/nimble_port.h"
#include "os/os_mbuf.h"
#include "services/gap/ble_svc_gap.h"

#include "drone_protocol.h"
#include "ble_uart.h"

static const char *TAG = "ble_uart";

/* Nordic UART Service 的 128 位 UUID，按 BLE 小端字节序排列。 */
static const ble_uuid128_t s_uart_svc_uuid = BLE_UUID128_INIT(
    0x9E, 0xCA, 0xDC, 0x24, 0x0E, 0xE5, 0xA9, 0xE0,
    0x93, 0xF3, 0xA3, 0xB5, 0x01, 0x00, 0x40, 0x6E);
static const ble_uuid128_t s_uart_rx_uuid = BLE_UUID128_INIT(
    0x9E, 0xCA, 0xDC, 0x24, 0x0E, 0xE5, 0xA9, 0xE0,
    0x93, 0xF3, 0xA3, 0xB5, 0x02, 0x00, 0x40, 0x6E);
static const ble_uuid128_t s_uart_tx_uuid = BLE_UUID128_INIT(
    0x9E, 0xCA, 0xDC, 0x24, 0x0E, 0xE5, 0xA9, 0xE0,
    0x93, 0xF3, 0xA3, 0xB5, 0x03, 0x00, 0x40, 0x6E);

static uint16_t s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
static drone_transport_control_cb s_control_cb = NULL;
static void *s_user_ctx = NULL;
static bool s_initialized = false;

/** GATT 写回调：收到控制包后交给统一回调。 */
static int ble_uart_access_cb(uint16_t conn_handle, uint16_t attr_handle,
                              struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    uint8_t buffer[DRONE_CONTROL_PACKET_SIZE] = {0};
    uint16_t len;

    (void)conn_handle;
    (void)attr_handle;
    (void)arg;

    if (ctxt->op != BLE_GATT_ACCESS_OP_WRITE_CHR) {
        return BLE_ATT_ERR_UNLIKELY;
    }

    len = (uint16_t)OS_MBUF_PKTLEN(ctxt->om);
    if (len > sizeof(buffer)) {
        len = sizeof(buffer);
    }
    if (os_mbuf_copydata(ctxt->om, 0, len, buffer) != 0) {
        return BLE_ATT_ERR_UNLIKELY;
    }

    if (s_control_cb != NULL) {
        drone_control_t control = {0};
        if (drone_protocol_decode_control(buffer, len, &control) == ESP_OK) {
            s_control_cb(&control, s_user_ctx);
        }
    }
    return 0;
}

/** UART 服务特征定义：RX 可写，TX 可读可通知。 */
static const struct ble_gatt_chr_def s_chars[] = {
    {
        .uuid = &s_uart_rx_uuid.u,
        .access_cb = ble_uart_access_cb,
        .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP,
    },
    {
        .uuid = &s_uart_tx_uuid.u,
        .access_cb = NULL,
        .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
    },
    {0},
};

/** GATT 服务定义。 */
static const struct ble_gatt_svc_def s_services[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &s_uart_svc_uuid.u,
        .characteristics = s_chars,
    },
    {0},
};

/** GAP 连接回调：记录当前连接句柄，断开后重新广播。 */
static int ble_uart_gap_cb(struct ble_gap_event *event, void *arg)
{
    (void)arg;

    switch (event->type) {
        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) {
                s_conn_handle = event->connect.conn_handle;
                ESP_LOGI(TAG, "BLE 已连接");
            } else {
                s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
                (void)ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, BLE_HS_FOREVER, NULL,
                                        ble_uart_gap_cb, NULL);
            }
            break;
        case BLE_GAP_EVENT_DISCONNECT:
            s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
            (void)ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, BLE_HS_FOREVER, NULL,
                                    ble_uart_gap_cb, NULL);
            break;
        default:
            break;
    }
    return 0;
}

/** 广播设备名与 UART 服务 UUID。 */
static void ble_uart_advertise(void)
{
    const ble_uuid_t *uuids[] = {&s_uart_svc_uuid.u};
    struct ble_hs_adv_fields fields;
    struct ble_gap_adv_params params;

    memset(&fields, 0, sizeof(fields));
    fields.name = (const uint8_t *)CONFIG_DRONE_BLE_DEVICE_NAME;
    fields.name_len = strlen(CONFIG_DRONE_BLE_DEVICE_NAME);
    fields.name_is_complete = 1;
    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    fields.svc_uuids = uuids;
    fields.num_svc_uuids = 1;
    (void)ble_hs_adv_set_fields(&fields);

    memset(&params, 0, sizeof(params));
    params.conn_mode = BLE_GAP_CONN_MODE_UND;
    params.disc_mode = BLE_GAP_DISC_MODE_GEN;
    (void)ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, BLE_HS_FOREVER, &params, ble_uart_gap_cb,
                            NULL);
}

/** NimBLE 协议栈同步完成后启动广播。 */
static void ble_uart_on_sync(void)
{
    ble_uart_advertise();
}

/** NimBLE host 任务。 */
static void ble_uart_host_task(void *param)
{
    (void)param;
    nimble_port_run();
    nimble_port_freertos_deinit();
}

esp_err_t ble_uart_init(drone_transport_control_cb cb, void *user_ctx)
{
    if (cb == NULL || s_initialized) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t err = esp_nimble_hci_init();
    if (err != ESP_OK) {
        return err;
    }

    nimble_port_init();
    ble_hs_cfg.sync_cb = ble_uart_on_sync;

    err = ble_gatts_count_cfg(s_services);
    if (err != 0) {
        return ESP_FAIL;
    }
    err = ble_gatts_add_svcs(s_services);
    if (err != 0) {
        return ESP_FAIL;
    }

    ble_svc_gap_init();
    ble_svc_gap_device_name_set(CONFIG_DRONE_BLE_DEVICE_NAME);

    s_control_cb = cb;
    s_user_ctx = user_ctx;
    s_initialized = true;
    nimble_port_freertos_init(ble_uart_host_task);
    return ESP_OK;
}

esp_err_t ble_uart_send_state(const drone_state_t *state)
{
    uint8_t packet[DRONE_STATE_PACKET_SIZE] = {0};
    size_t out_len = 0;

    if (state == NULL || !s_initialized || s_conn_handle == BLE_HS_CONN_HANDLE_NONE) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t err = drone_protocol_encode_state(state, packet, sizeof(packet), &out_len);
    if (err != ESP_OK) {
        return err;
    }

    (void)ble_gatt_notify(s_conn_handle, &s_chars[1], packet, (uint16_t)out_len);
    return ESP_OK;
}

esp_err_t ble_uart_deinit(void)
{
    if (!s_initialized) {
        return ESP_OK;
    }

    (void)ble_gap_adv_stop();
    nimble_port_stop();
    s_control_cb = NULL;
    s_user_ctx = NULL;
    s_initialized = false;
    return ESP_OK;
}
