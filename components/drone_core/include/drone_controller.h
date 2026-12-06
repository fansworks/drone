/**
 * @file drone_controller.h
 * @brief 飞控状态机与动作 API。
 *
 * 该组件负责把控制量、按键、传感器状态转换为安全输出，并生成遥测状态快照。
 */

#ifndef DRONE_CONTROLLER_H
#define DRONE_CONTROLLER_H

#include "esp_err.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 飞控控制器不透明句柄。 */
typedef struct drone_controller_t drone_controller_t;

/**
 * @brief 创建飞控控制器。
 * @param out 控制器句柄输出。
 * @param mode 飞行模式。
 * @return ESP_OK 成功；ESP_ERR_INVALID_ARG 参数为空；ESP_ERR_NO_MEM 分配失败。
 */
esp_err_t drone_controller_create(drone_controller_t **out, drone_flight_mode_t mode);

/** @brief 销毁飞控控制器。 */
void drone_controller_destroy(drone_controller_t *ctx);

/**
 * @brief 更新融合校准值。
 * @param cal 三个融合校准值。
 * @param out_calibrated 是否校准通过；可为空。
 * @return ESP_OK 成功；ESP_ERR_INVALID_ARG 参数为空。
 */
esp_err_t drone_controller_update_calibration(drone_controller_t *ctx, const int32_t cal[3],
                                              bool *out_calibrated);

/** @brief 更新姿态角，单位为角度乘以 100。 */
esp_err_t drone_controller_update_attitude(drone_controller_t *ctx, const int16_t angles_x100[3]);

/** @brief 更新遥测输入：电池 10mV 值与相对高度厘米。 */
esp_err_t drone_controller_update_telemetry(drone_controller_t *ctx, int16_t battery_mv_div10,
                                            int16_t altitude_cm);

/** @brief 设置传感器故障标志；故障时会锁死电机输出。 */
esp_err_t drone_controller_set_sensor_fault(drone_controller_t *ctx, bool fault);

/** @brief 应用摇杆控制量。急停或故障状态下忽略输入。 */
esp_err_t drone_controller_apply_control(drone_controller_t *ctx, const drone_control_t *control);

/** @brief 处理动作键位掩码。 */
esp_err_t drone_controller_handle_buttons(drone_controller_t *ctx, uint8_t buttons);

/** @brief 起飞到指定悬停高度，单位厘米。 */
esp_err_t drone_controller_take_off(drone_controller_t *ctx, uint16_t distance_cm);

/** @brief 缓慢降落，降落过程中仍允许姿态控制。 */
esp_err_t drone_controller_landing(drone_controller_t *ctx);

/** @brief 紧急停止：立即锁死电机并禁止继续控制。 */
esp_err_t drone_controller_stop(drone_controller_t *ctx);

/** @brief 读取当前控制量，供混控器使用。 */
esp_err_t drone_controller_get_control(const drone_controller_t *ctx, drone_control_t *control);

/** @brief 生成状态快照，供遥测编码使用。 */
esp_err_t drone_controller_read_states(const drone_controller_t *ctx, drone_state_t *state);

/** @brief 获取当前飞行状态。 */
drone_flight_state_t drone_controller_get_flight_state(const drone_controller_t *ctx);

#ifdef __cplusplus
}
#endif

#endif /* DRONE_CONTROLLER_H */
