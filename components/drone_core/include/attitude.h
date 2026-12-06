/**
 * @file attitude.h
 * @brief 姿态融合接口。
 *
 * 使用加速度计低频姿态与陀螺仪高频积分做互补滤波。
 * 本实现为静态迁移基线，真机阶段需重新标定方向与滤波系数。
 */

#ifndef ATTITUDE_H
#define ATTITUDE_H

#include "esp_err.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 姿态融合状态。 */
typedef struct {
    float roll_x100;      /**< 横滚角，角度乘以 100。 */
    float pitch_x100;     /**< 俯仰角，角度乘以 100。 */
    float yaw_x100;       /**< 偏航角，角度乘以 100。 */
    bool initialized;     /**< 是否已完成首次初始化。 */
} attitude_t;

/** @brief 重置姿态融合状态。 */
void attitude_reset(attitude_t *att);

/**
 * @brief 更新姿态融合。
 *
 * @param att 融合状态。
 * @param accel 加速度计原始值。
 * @param gyro 陀螺仪原始值。
 * @param mag 电子罗盘原始值；当前版本仅保留接口，不参与偏航修正。
 * @param dt 采样周期，单位秒。
 * @param out_x100 输出三个角度，单位角度乘以 100。
 * @return ESP_OK 成功；ESP_ERR_INVALID_ARG 参数为空或 dt 非正。
 */
esp_err_t attitude_update(attitude_t *att, const drone_vector3_t *accel,
                          const drone_vector3_t *gyro, const drone_vector3_t *mag, float dt,
                          int16_t out_x100[3]);

#ifdef __cplusplus
}
#endif

#endif /* ATTITUDE_H */
