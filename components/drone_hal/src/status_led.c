/**
 * @file status_led.c
 * @brief 状态 LED 实现。
 *
 *  blink 功能使用独立 FreeRTOS 任务；同一 LED 重复调用会先删除旧任务。
 */

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "status_led.h"

static const int s_led_gpio[4] = {
    CONFIG_DRONE_LED_CHARGE_GPIO,
    CONFIG_DRONE_LED_POWER_GPIO,
    CONFIG_DRONE_LED_CALIB_GPIO,
    CONFIG_DRONE_LED_NETWORK_GPIO,
};

static TaskHandle_t s_blink_task[4] = {NULL};

/** LED 闪烁任务参数。 */
typedef struct {
    drone_led_t led;     /**< LED 类型。 */
    uint32_t half_period_ms; /**< 半周期，单位毫秒。 */
} led_blink_arg_t;

static void led_blink_task(void *arg)
{
    led_blink_arg_t *params = (led_blink_arg_t *)arg;
    bool on = false;

    while (true) {
        on = !on;
        (void)status_led_set(params->led, on);
        vTaskDelay(pdMS_TO_TICKS(params->half_period_ms));
    }
}

esp_err_t status_led_init(void)
{
    for (int i = 0; i < 4; ++i) {
        gpio_config_t conf = {
            .pin_bit_mask = (1ULL << s_led_gpio[i]),
            .mode = GPIO_MODE_OUTPUT,
            .pull_up_en = GPIO_PULLUP_DISABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE,
        };
        esp_err_t err = gpio_config(&conf);
        if (err != ESP_OK) {
            return err;
        }
        (void)status_led_set((drone_led_t)i, false);
    }
    return ESP_OK;
}

esp_err_t status_led_set(drone_led_t led, bool on)
{
    if ((int)led < 0 || (int)led >= 4) {
        return ESP_ERR_INVALID_ARG;
    }

    return gpio_set_level((gpio_num_t)s_led_gpio[led], on ? 1 : 0);
}

esp_err_t status_led_blink(drone_led_t led, uint32_t period_ms)
{
    static led_blink_arg_t args[4];

    if ((int)led < 0 || (int)led >= 4 || period_ms < 2U) {
        return ESP_ERR_INVALID_ARG;
    }

    if (s_blink_task[led] != NULL) {
        vTaskDelete(s_blink_task[led]);
        s_blink_task[led] = NULL;
    }

    args[led].led = led;
    args[led].half_period_ms = period_ms / 2U;
    xTaskCreate(led_blink_task, "led_blink", 2048, &args[led], 2, &s_blink_task[led]);
    return ESP_OK;
}
