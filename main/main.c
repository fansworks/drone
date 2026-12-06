/**
 * @file main.c
 * @brief ESP-IDF 主程序：初始化外设、创建 FreeRTOS 任务并串联各组件。
 *
 * 职责：
 * - 初始化 NVS、传感器、HAL、飞控核心与传输层；
 * - 把传输层收到的控制包投递到飞控任务；
 * - 以固定周期执行传感器读取、姿态融合、控制环与电机输出；
 * - 以旧示例兼容的 50ms 周期回传遥测状态。
 *
 * 注意：
 * - 本文件只做编排，不实现具体算法；
 * - 引脚与硬件参数均为静态迁移默认值，需在下一次真机阶段确认；
 * - 阶段一不做真机烧录与飞行验证。
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "nvs_flash.h"

#include "attitude.h"
#include "battery_adc.h"
#include "ble_uart.h"
#include "button.h"
#include "drone_controller.h"
#include "drone_protocol.h"
#include "drone_sensor_bus.h"
#include "drone_transport.h"
#include "drone_types.h"
#include "mixer.h"
#include "motor_pwm.h"
#include "qmc5883p.h"
#include "qmi8658a.h"
#include "spa06_003.h"
#include "status_led.h"
#include "wifi_udp.h"

static const char *TAG = "pydrone_main";

/** 应用上下文：在传输回调与控制任务之间传递控制包。 */
typedef struct {
    QueueHandle_t control_queue; /**< 控制包队列，元素类型为 drone_control_t。 */
} app_context_t;

static app_context_t s_app;
static drone_controller_t *s_controller = NULL;

/**
 * @brief 传输层控制包回调。
 *
 * 回调运行在通信任务上下文，只做入队，不访问飞控状态，避免跨任务竞争。
 */
static void on_control_packet(const drone_control_t *control, void *user_ctx)
{
    app_context_t *ctx = (app_context_t *)user_ctx;
    if (ctx == NULL || ctx->control_queue == NULL || control == NULL) {
        return;
    }

    drone_control_t copy = *control;
    (void)xQueueSend(ctx->control_queue, &copy, 0);
}

/**
 * @brief 初始化非易失性存储。
 *
 * 若 NVS 版本不匹配或空间不足，则擦除后重新初始化。
 * 阶段一仅提供初始化入口，不保存校准参数。
 */
static esp_err_t app_init_nvs(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    return err;
}

/**
 * @brief 传感器与控制任务。
 *
 * 周期由 CONFIG_DRONE_CONTROL_HZ 决定。任务内不执行阻塞式网络发送。
 */
static void control_task(void *arg)
{
    app_context_t *ctx = (app_context_t *)arg;
    drone_controller_t *controller = s_controller;
    attitude_t attitude;
    drone_vector3_t accel = {0};
    drone_vector3_t gyro = {0};
    drone_vector3_t mag = {0};
    drone_control_t control = {0};
    uint16_t motor_duty[4] = {0};
    int32_t pressure_pa = 0;
    int16_t temperature_c100 = 0;
    int16_t battery_div10 = 0;
    int16_t angles_x100[3] = {0};
    int16_t altitude_cm = 0;
    uint16_t base_throttle = 0;
    drone_flight_state_t flight_state;
    const TickType_t period_ticks = pdMS_TO_TICKS(1000 / CONFIG_DRONE_CONTROL_HZ);

    if (controller == NULL) {
        ESP_LOGE(TAG, "飞控核心未初始化，控制任务退出");
        vTaskDelete(NULL);
    }
    attitude_reset(&attitude);

    while (true) {
        bool sensor_fault = false;
        if (qmi8658a_read(&accel, &gyro) != ESP_OK) {
            sensor_fault = true;
        }
        if (qmc5883p_read(&mag) != ESP_OK) {
            sensor_fault = true;
        }
        if (spa06_003_read(&pressure_pa, &temperature_c100) != ESP_OK) {
            sensor_fault = true;
        }
        if (battery_adc_read_mv_div10(&battery_div10) != ESP_OK) {
            sensor_fault = true;
        }

        /* 相对高度使用静态基准气压估算；真机阶段需用校准点重新标定。 */
        altitude_cm = (int16_t)((101325 - pressure_pa) / 100);

        (void)drone_controller_set_sensor_fault(controller, sensor_fault);
        (void)attitude_update(&attitude, &accel, &gyro, &mag, 1.0f / CONFIG_DRONE_CONTROL_HZ,
                              angles_x100);
        (void)drone_controller_update_attitude(controller, angles_x100);
        (void)drone_controller_update_telemetry(controller, battery_div10, altitude_cm);

        drone_control_t pending = {0};
        while (xQueueReceive(ctx->control_queue, &pending, 0) == pdTRUE) {
            (void)drone_controller_apply_control(controller, &pending);
            (void)drone_controller_handle_buttons(controller, pending.buttons);
        }

        if (drone_controller_get_control(controller, &control) != ESP_OK) {
            (void)memset(&control, 0, sizeof(control));
        }
        /* 只有飞行或降落状态才给基础油门，避免地面误转。 */
        flight_state = drone_controller_get_flight_state(controller);
        base_throttle = (flight_state == DRONE_FLIGHT_STATE_FLYING ||
                         flight_state == DRONE_FLIGHT_STATE_LANDING)
                            ? CONFIG_DRONE_BASE_THROTTLE
                            : 0U;

        if (drone_mixer_mix(&control, base_throttle, motor_duty) == ESP_OK) {
            (void)motor_pwm_set_all(motor_duty);
        } else {
            (void)motor_pwm_stop();
        }

        vTaskDelay(period_ticks);
    }
}

/**
 * @brief 遥测任务。
 *
 * 以旧示例兼容的 50ms 周期读取状态并交给传输层发送。
 */
static void telemetry_task(void *arg)
{
    app_context_t *ctx = (app_context_t *)arg;
    const TickType_t period_ticks = pdMS_TO_TICKS(CONFIG_DRONE_TELEMETRY_PERIOD_MS);
    (void)ctx;

    while (true) {
        drone_state_t state = {0};
        (void)drone_controller_read_states(s_controller, &state);
        (void)drone_transport_send_state(&state);
        vTaskDelay(period_ticks);
    }
}

/**
 * @brief 应用入口。
 */
void app_main(void)
{
    ESP_LOGI(TAG, "pyDrone 静态迁移版本启动");

    ESP_ERROR_CHECK(app_init_nvs());
    ESP_ERROR_CHECK(drone_sensor_bus_init());
    ESP_ERROR_CHECK(qmi8658a_init());
    ESP_ERROR_CHECK(qmc5883p_init());
    ESP_ERROR_CHECK(spa06_003_init());
    ESP_ERROR_CHECK(battery_adc_init());

    ESP_ERROR_CHECK(motor_pwm_init());
    ESP_ERROR_CHECK(status_led_init());
    ESP_ERROR_CHECK(button_init());

    s_app.control_queue = xQueueCreate(8, sizeof(drone_control_t));
    if (s_app.control_queue == NULL) {
        ESP_LOGE(TAG, "控制队列创建失败");
        return;
    }

    ESP_ERROR_CHECK(drone_controller_create(&s_controller,
                                            (drone_flight_mode_t)CONFIG_DRONE_FLIGHT_MODE));

    ESP_ERROR_CHECK(drone_transport_init(on_control_packet, &s_app));

    (void)status_led_set(DRONE_LED_POWER, true);
    (void)status_led_blink(DRONE_LED_NETWORK, 1000);

    xTaskCreate(control_task, "drone_ctrl", 4096, &s_app, 5, NULL);
    xTaskCreate(telemetry_task, "drone_tlm", 3072, &s_app, 4, NULL);
}
