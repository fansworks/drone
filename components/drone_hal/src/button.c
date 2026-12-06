/**
 * @file button.c
 * @brief 功能按键实现。
 *
 * 使用简单时间窗消抖；阶段一仅提供读取接口，复杂键值语义留待真机阶段确认。
 */

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "button.h"

#define BUTTON_DEBOUNCE_MS (20U)

static uint8_t s_last_state = 1U;
static TickType_t s_last_change_tick = 0;

esp_err_t button_init(void)
{
    gpio_config_t conf = {
        .pin_bit_mask = (1ULL << CONFIG_DRONE_BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    return gpio_config(&conf);
}

uint8_t button_read(void)
{
    uint8_t raw = gpio_get_level((gpio_num_t)CONFIG_DRONE_BUTTON_GPIO) ? 1U : 0U;
    TickType_t now = xTaskGetTickCount();

    if (raw != s_last_state) {
        if ((now - s_last_change_tick) >= pdMS_TO_TICKS(BUTTON_DEBOUNCE_MS)) {
            s_last_state = raw;
            s_last_change_tick = now;
        }
    }
    return s_last_state == 0U ? 1U : 0U;
}
