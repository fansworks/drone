/**
 * @file motor_pwm.h
 * @brief 四路电机 PWM 接口。
 */

#ifndef MOTOR_PWM_H
#define MOTOR_PWM_H

#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t motor_pwm_init(void);
esp_err_t motor_pwm_set_all(const uint16_t duty[4]);
esp_err_t motor_pwm_stop(void);

#ifdef __cplusplus
}
#endif

#endif /* MOTOR_PWM_H */
