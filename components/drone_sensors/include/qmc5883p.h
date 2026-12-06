/**
 * @file qmc5883p.h
 * @brief QMC5883P 电子罗盘驱动接口。
 *
 * 当前姿态融合仅保留磁强计输入，真机阶段再接入偏航修正。
 */

#ifndef QMC5883P_H
#define QMC5883P_H

#include "esp_err.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t qmc5883p_init(void);
esp_err_t qmc5883p_read(drone_vector3_t *mag);

#ifdef __cplusplus
}
#endif

#endif /* QMC5883P_H */
