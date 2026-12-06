/**
 * @file mixer.c
 * @brief 四轴 X 型电机混控实现。
 *
 * 混控公式（静态迁移默认值）：
 * - 左前 = base + roll + pitch - yaw
 * - 右前 = base - roll + pitch + yaw
 * - 左后 = base + roll - pitch + yaw
 * - 右后 = base - roll - pitch - yaw
 *
 * 控制量范围 [-100, 100]，按 5 倍放大后叠加到 0-1000 的 PWM 占空比。
 * 电机方向与四轴实际装机方向需在真机阶段确认。
 */

#include "mixer.h"

#define DRONE_MIXER_STICK_SCALE 5

static uint16_t drone_mixer_clamp(int32_t value)
{
    if (value < 0) {
        return 0U;
    }
    if (value > 1000) {
        return 1000U;
    }
    return (uint16_t)value;
}

esp_err_t drone_mixer_mix(const drone_control_t *control, uint16_t base_throttle, uint16_t out[4])
{
    int32_t roll;
    int32_t pitch;
    int32_t yaw;
    int32_t base;

    if (control == NULL || out == NULL || base_throttle > 1000U) {
        return ESP_ERR_INVALID_ARG;
    }

    roll = (int32_t)control->roll * DRONE_MIXER_STICK_SCALE;
    pitch = (int32_t)control->pitch * DRONE_MIXER_STICK_SCALE;
    yaw = (int32_t)control->yaw * DRONE_MIXER_STICK_SCALE;
    base = (int32_t)base_throttle;

    out[0] = drone_mixer_clamp(base + roll + pitch - yaw);
    out[1] = drone_mixer_clamp(base - roll + pitch + yaw);
    out[2] = drone_mixer_clamp(base + roll - pitch + yaw);
    out[3] = drone_mixer_clamp(base - roll - pitch - yaw);

    return ESP_OK;
}
