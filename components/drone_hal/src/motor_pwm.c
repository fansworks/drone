/**
 * @file motor_pwm.c
 * @brief 四路电机 PWM 实现。
 *
 * 占空比输入范围 0-1000，对应 10 位 LEDC 的 0-1000。
 * 电机方向与频率需在真机阶段按电调/驱动电路确认。
 */

#include "driver/ledc.h"
#include "esp_log.h"

#include "motor_pwm.h"

static const char *TAG = "motor_pwm";

#define MOTOR_PWM_FREQ_HZ     (20000U)
#define MOTOR_PWM_MAX_DUTY    (1000U)

static const int s_motor_gpio[4] = {
    CONFIG_DRONE_MOTOR_FL_GPIO,
    CONFIG_DRONE_MOTOR_FR_GPIO,
    CONFIG_DRONE_MOTOR_RL_GPIO,
    CONFIG_DRONE_MOTOR_RR_GPIO,
};

esp_err_t motor_pwm_init(void)
{
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = MOTOR_PWM_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };

    esp_err_t err = ledc_timer_config(&timer);
    if (err != ESP_OK) {
        return err;
    }

    for (int i = 0; i < 4; ++i) {
        ledc_channel_config_t channel = {
            .gpio_num = s_motor_gpio[i],
            .speed_mode = LEDC_LOW_SPEED_MODE,
            .channel = (ledc_channel_t)(LEDC_CHANNEL_0 + i),
            .intr_type = LEDC_INTR_DISABLE,
            .timer_sel = LEDC_TIMER_0,
            .duty = 0,
            .hpoint = 0,
        };
        err = ledc_channel_config(&channel);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "电机通道 %d 初始化失败", i);
            return err;
        }
    }
    return ESP_OK;
}

esp_err_t motor_pwm_set_all(const uint16_t duty[4])
{
    if (duty == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    for (int i = 0; i < 4; ++i) {
        uint16_t value = duty[i] > MOTOR_PWM_MAX_DUTY ? MOTOR_PWM_MAX_DUTY : duty[i];
        ledc_set_duty(LEDC_LOW_SPEED_MODE, (ledc_channel_t)(LEDC_CHANNEL_0 + i), value);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, (ledc_channel_t)(LEDC_CHANNEL_0 + i));
    }
    return ESP_OK;
}

esp_err_t motor_pwm_stop(void)
{
    uint16_t zero[4] = {0, 0, 0, 0};
    return motor_pwm_set_all(zero);
}
