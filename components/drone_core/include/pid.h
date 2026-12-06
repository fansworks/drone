/**
 * @file pid.h
 * @brief 通用 PID 控制器接口。
 *
 * 积分项与输出项均有限幅，避免积分饱和与电机输出突变。
 */

#ifndef PID_H
#define PID_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** PID 控制器参数与状态。 */
typedef struct {
    float kp;             /**< 比例系数。 */
    float ki;             /**< 积分系数。 */
    float kd;             /**< 微分系数。 */
    float integral;       /**< 当前积分累计值。 */
    float prev_error;     /**< 上一次误差。 */
    float integral_min;   /**< 积分下限。 */
    float integral_max;   /**< 积分上限。 */
    float out_min;        /**< 输出下限。 */
    float out_max;        /**< 输出上限。 */
    bool initialized;     /**< 是否已有上一次误差。 */
} drone_pid_t;

/** @brief 初始化 PID 控制器。 */
void drone_pid_init(drone_pid_t *pid, float kp, float ki, float kd, float integral_min,
                    float integral_max, float out_min, float out_max);

/** @brief 计算一次 PID 输出。 */
float drone_pid_update(drone_pid_t *pid, float error, float dt);

#ifdef __cplusplus
}
#endif

#endif /* PID_H */
