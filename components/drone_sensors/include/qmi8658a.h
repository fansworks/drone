/**
 * @file qmi8658a.h
 * @brief QMI8658A IMU 驱动接口。
 *
 * 寄存器地址与换算系数均为静态迁移默认值，真机阶段需按数据手册确认。
 */

#ifndef QMI8658A_H
#define QMI8658A_H

#include "esp_err.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t qmi8658a_init(void);
esp_err_t qmi8658a_read(drone_vector3_t *accel, drone_vector3_t *gyro);

#ifdef __cplusplus
}
#endif

#endif /* QMI8658A_H */
