/**
 * @file mixer.h
 * @brief 四轴 X 型电机混控接口。
 *
 * 混控公式中的符号方向为静态迁移默认值，真机阶段需按机架朝向确认。
 */

#ifndef MIXER_H
#define MIXER_H

#include "esp_err.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 把控制量混控为四路电机占空比。
 *
 * @param control 摇杆控制量。
 * @param base_throttle 基础油门，范围 0-1000。
 * @param out 四路输出，顺序为左前、右前、左后、右后，范围 0-1000。
 * @return ESP_OK 成功；ESP_ERR_INVALID_ARG 参数为空或 base_throttle 越界。
 *
 * @note 急停或控制量为零且基础油门为零时输出全部为零。
 */
esp_err_t drone_mixer_mix(const drone_control_t *control, uint16_t base_throttle, uint16_t out[4]);

#ifdef __cplusplus
}
#endif

#endif /* MIXER_H */
