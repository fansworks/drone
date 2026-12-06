/**
 * @file attitude.c
 * @brief 互补滤波姿态融合实现。
 *
 * 公式：
 * - 加速度计低频姿态：roll = atan2(ay, az)，pitch = atan2(-ax, sqrt(ay^2 + az^2))；
 * - 陀螺仪高频积分：angle += gyro_rate * dt；
 * - 融合：angle = alpha * (angle + gyro_rate * dt) + (1 - alpha) * acc_angle。
 *
 * 单位：输入为传感器原始值，输出为角度乘以 100。
 * 真机阶段需要标定传感器量程、方向与 alpha。
 */

#include <math.h>

#include "attitude.h"

#define ATTITUDE_ALPHA 0.98f       /**< 陀螺仪权重，越大越平滑但漂移更明显。 */
#define ATTITUDE_ACCEL_SCALE 16384.0f /**< 假设加速度计量程为 ±2g 时的换算基准。 */
#define ATTITUDE_GYRO_SCALE 131.0f    /**< 假设陀螺仪量程为 ±250dps 时的换算基准。 */

void attitude_reset(attitude_t *att)
{
    if (att == NULL) {
        return;
    }
    att->roll_x100 = 0.0f;
    att->pitch_x100 = 0.0f;
    att->yaw_x100 = 0.0f;
    att->initialized = false;
}

esp_err_t attitude_update(attitude_t *att, const drone_vector3_t *accel,
                          const drone_vector3_t *gyro, const drone_vector3_t *mag, float dt,
                          int16_t out_x100[3])
{
    float ax;
    float ay;
    float az;
    float gx;
    float gz;
    float acc_roll;
    float acc_pitch;
    float gyro_roll_step;
    float gyro_yaw_step;

    if (att == NULL || accel == NULL || gyro == NULL || out_x100 == NULL || dt <= 0.0f) {
        return ESP_ERR_INVALID_ARG;
    }
    (void)mag; /* 电子罗盘接口保留，真机阶段再接入偏航修正。 */

    ax = (float)accel->x / ATTITUDE_ACCEL_SCALE;
    ay = (float)accel->y / ATTITUDE_ACCEL_SCALE;
    az = (float)accel->z / ATTITUDE_ACCEL_SCALE;

    gx = (float)gyro->x / ATTITUDE_GYRO_SCALE;
    gz = (float)gyro->z / ATTITUDE_GYRO_SCALE;

    acc_roll = atan2f(ay, az) * 180.0f / (float)M_PI;
    acc_pitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / (float)M_PI;
    gyro_roll_step = gx * dt;
    gyro_yaw_step = gz * dt;

    if (!att->initialized) {
        att->roll_x100 = acc_roll * 100.0f;
        att->pitch_x100 = acc_pitch * 100.0f;
        att->yaw_x100 = 0.0f;
        att->initialized = true;
    } else {
        att->roll_x100 = ATTITUDE_ALPHA * (att->roll_x100 / 100.0f + gyro_roll_step) * 100.0f +
                         (1.0f - ATTITUDE_ALPHA) * acc_roll * 100.0f;
        att->pitch_x100 = ATTITUDE_ALPHA * (att->pitch_x100 / 100.0f) * 100.0f +
                          (1.0f - ATTITUDE_ALPHA) * acc_pitch * 100.0f;
        att->yaw_x100 += gyro_yaw_step * 100.0f;
    }

    out_x100[0] = (int16_t)att->roll_x100;
    out_x100[1] = (int16_t)att->pitch_x100;
    out_x100[2] = (int16_t)att->yaw_x100;
    return ESP_OK;
}
