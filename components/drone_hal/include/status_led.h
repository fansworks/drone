/**
 * @file status_led.h
 * @brief 状态 LED 接口。
 */

#ifndef STATUS_LED_H
#define STATUS_LED_H

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 板载 LED 类型。 */
typedef enum {
    DRONE_LED_CHARGE = 0,  /**< 充电指示，橙色。 */
    DRONE_LED_POWER = 1,   /**< 电源指示，红色。 */
    DRONE_LED_CALIB = 2,   /**< 校准指示，蓝色。 */
    DRONE_LED_NETWORK = 3  /**< 联网指示，绿色。 */
} drone_led_t;

esp_err_t status_led_init(void);
esp_err_t status_led_set(drone_led_t led, bool on);
esp_err_t status_led_blink(drone_led_t led, uint32_t period_ms);

#ifdef __cplusplus
}
#endif

#endif /* STATUS_LED_H */
