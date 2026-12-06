/**
 * @file pid.c
 * @brief PID 控制器实现。
 *
 * 离散公式：
 * output = Kp * error + Ki * integral + Kd * (error - last_error) / dt
 *
 * 积分项与输出项均限幅，避免积分饱和导致电机输出突变。
 */

#include <stddef.h>

#include "pid.h"

void drone_pid_init(drone_pid_t *pid, float kp, float ki, float kd, float integral_min,
                    float integral_max, float out_min, float out_max)
{
    if (pid == NULL) {
        return;
    }

    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
    pid->integral_min = integral_min;
    pid->integral_max = integral_max;
    pid->out_min = out_min;
    pid->out_max = out_max;
    pid->initialized = false;
}

float drone_pid_update(drone_pid_t *pid, float error, float dt)
{
    float derivative;
    float output;

    if (pid == NULL || dt <= 0.0f) {
        return 0.0f;
    }

    pid->integral += error * dt;
    if (pid->integral < pid->integral_min) {
        pid->integral = pid->integral_min;
    } else if (pid->integral > pid->integral_max) {
        pid->integral = pid->integral_max;
    }

    derivative = pid->initialized ? (error - pid->prev_error) / dt : 0.0f;
    pid->prev_error = error;
    pid->initialized = true;

    output = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
    if (output < pid->out_min) {
        output = pid->out_min;
    } else if (output > pid->out_max) {
        output = pid->out_max;
    }
    return output;
}
