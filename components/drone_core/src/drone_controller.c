/**
 * @file drone_controller.c
 * @brief 飞控状态机实现。
 *
 * 状态机规则：
 * - 未完成校准或传感器故障时禁止电机输出；
 * - 急停后只能重新起飞恢复；
 * - 降落过程中允许姿态控制，便于人工修正落点。
 */

#include <stdlib.h>
#include <string.h>

#include "drone_controller.h"

/** 飞控控制器内部结构，对外不透明。 */
struct drone_controller_t {
    drone_flight_mode_t mode;          /**< 飞行模式。 */
    drone_flight_state_t state;        /**< 当前飞行状态。 */
    int32_t cal[3];                    /**< 最近一次融合校准值。 */
    bool calibrated;                   /**< 校准是否通过。 */
    bool sensor_fault;                 /**< 传感器是否故障。 */
    drone_control_t control;           /**< 当前摇杆控制量。 */
    int16_t angles_x100[3];            /**< 姿态角，角度乘以 100。 */
    int16_t battery_mv_div10;          /**< 电池电压，单位 10mV。 */
    int16_t altitude_cm;               /**< 相对高度，单位厘米。 */
    uint16_t target_altitude_cm;       /**< 起飞目标高度，单位厘米。 */
};

/** 判断当前状态是否允许姿态控制输出。 */
static bool drone_controller_output_enabled(const drone_controller_t *ctx)
{
    return ctx->calibrated && !ctx->sensor_fault &&
           (ctx->state == DRONE_FLIGHT_STATE_READY || ctx->state == DRONE_FLIGHT_STATE_FLYING ||
            ctx->state == DRONE_FLIGHT_STATE_LANDING);
}

/** 把控制量清零，用于急停与故障态。 */
static void drone_controller_clear_control(drone_controller_t *ctx)
{
    memset(&ctx->control, 0, sizeof(ctx->control));
}

esp_err_t drone_controller_create(drone_controller_t **out, drone_flight_mode_t mode)
{
    drone_controller_t *ctx;

    if (out == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    *out = NULL;

    ctx = (drone_controller_t *)calloc(1, sizeof(*ctx));
    if (ctx == NULL) {
        return ESP_ERR_NO_MEM;
    }

    ctx->mode = mode;
    ctx->state = DRONE_FLIGHT_STATE_CALIBRATING;
    ctx->target_altitude_cm = DRONE_DEFAULT_TAKE_OFF_CM;
    *out = ctx;
    return ESP_OK;
}

void drone_controller_destroy(drone_controller_t *ctx)
{
    free(ctx);
}

esp_err_t drone_controller_update_calibration(drone_controller_t *ctx, const int32_t cal[3],
                                              bool *out_calibrated)
{
    bool passed;

    if (ctx == NULL || cal == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    ctx->cal[0] = cal[0];
    ctx->cal[1] = cal[1];
    ctx->cal[2] = cal[2];

    passed = cal[0] < DRONE_CALIBRATION_THRESHOLD && cal[1] < DRONE_CALIBRATION_THRESHOLD &&
             cal[2] < DRONE_CALIBRATION_THRESHOLD;
    ctx->calibrated = passed;

    if (ctx->sensor_fault) {
        ctx->state = DRONE_FLIGHT_STATE_FAULT;
    } else if (passed) {
        ctx->state = DRONE_FLIGHT_STATE_READY;
    } else {
        ctx->state = DRONE_FLIGHT_STATE_CALIBRATING;
    }

    if (out_calibrated != NULL) {
        *out_calibrated = passed;
    }
    return ESP_OK;
}

esp_err_t drone_controller_update_attitude(drone_controller_t *ctx, const int16_t angles_x100[3])
{
    if (ctx == NULL || angles_x100 == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    ctx->angles_x100[0] = angles_x100[0];
    ctx->angles_x100[1] = angles_x100[1];
    ctx->angles_x100[2] = angles_x100[2];
    return ESP_OK;
}

esp_err_t drone_controller_update_telemetry(drone_controller_t *ctx, int16_t battery_mv_div10,
                                            int16_t altitude_cm)
{
    if (ctx == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    ctx->battery_mv_div10 = battery_mv_div10;
    ctx->altitude_cm = altitude_cm;
    return ESP_OK;
}

esp_err_t drone_controller_set_sensor_fault(drone_controller_t *ctx, bool fault)
{
    if (ctx == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    ctx->sensor_fault = fault;
    if (fault) {
        ctx->state = DRONE_FLIGHT_STATE_FAULT;
        drone_controller_clear_control(ctx);
    } else if (ctx->state == DRONE_FLIGHT_STATE_FAULT) {
        ctx->state = ctx->calibrated ? DRONE_FLIGHT_STATE_READY : DRONE_FLIGHT_STATE_CALIBRATING;
    }
    return ESP_OK;
}

esp_err_t drone_controller_apply_control(drone_controller_t *ctx, const drone_control_t *control)
{
    if (ctx == NULL || control == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (!drone_controller_output_enabled(ctx)) {
        return ESP_OK;
    }

    ctx->control.roll = control->roll;
    ctx->control.pitch = control->pitch;
    ctx->control.yaw = control->yaw;
    ctx->control.thrust = control->thrust;
    memcpy(ctx->control.raw, control->raw, sizeof(ctx->control.raw));
    return ESP_OK;
}

esp_err_t drone_controller_handle_buttons(drone_controller_t *ctx, uint8_t buttons)
{
    esp_err_t err = ESP_OK;

    if (ctx == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (buttons == DRONE_BUTTON_STOP) {
        return drone_controller_stop(ctx);
    }

    if (ctx->state == DRONE_FLIGHT_STATE_FAULT ||
        ctx->state == DRONE_FLIGHT_STATE_EMERGENCY_STOP) {
        return ESP_OK;
    }

    if (buttons == DRONE_BUTTON_TAKE_OFF) {
        err = drone_controller_take_off(ctx, DRONE_DEFAULT_TAKE_OFF_CM);
    } else if (buttons == DRONE_BUTTON_LAND) {
        err = drone_controller_landing(ctx);
    }

    return err;
}

esp_err_t drone_controller_take_off(drone_controller_t *ctx, uint16_t distance_cm)
{
    if (ctx == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!ctx->calibrated || ctx->sensor_fault ||
        ctx->state == DRONE_FLIGHT_STATE_EMERGENCY_STOP) {
        return ESP_ERR_INVALID_STATE;
    }

    ctx->target_altitude_cm = distance_cm;
    ctx->state = DRONE_FLIGHT_STATE_FLYING;
    return ESP_OK;
}

esp_err_t drone_controller_landing(drone_controller_t *ctx)
{
    if (ctx == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (ctx->state == DRONE_FLIGHT_STATE_FAULT ||
        ctx->state == DRONE_FLIGHT_STATE_EMERGENCY_STOP) {
        return ESP_ERR_INVALID_STATE;
    }

    ctx->state = DRONE_FLIGHT_STATE_LANDING;
    return ESP_OK;
}

esp_err_t drone_controller_stop(drone_controller_t *ctx)
{
    if (ctx == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    ctx->state = DRONE_FLIGHT_STATE_EMERGENCY_STOP;
    drone_controller_clear_control(ctx);
    return ESP_OK;
}

esp_err_t drone_controller_get_control(const drone_controller_t *ctx, drone_control_t *control)
{
    if (ctx == NULL || control == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (!drone_controller_output_enabled(ctx)) {
        memset(control, 0, sizeof(*control));
        return ESP_OK;
    }

    *control = ctx->control;
    return ESP_OK;
}

esp_err_t drone_controller_read_states(const drone_controller_t *ctx, drone_state_t *state)
{
    if (ctx == NULL || state == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    memset(state, 0, sizeof(*state));
    state->roll_x100 = ctx->angles_x100[0];
    state->pitch_x100 = ctx->angles_x100[1];
    state->yaw_x100 = ctx->angles_x100[2];

    /* 旧示例把遥控器控制量放大显示，这里按相同倍率还原。 */
    state->ctrl_roll = (int16_t)(ctx->control.roll * 10);
    state->ctrl_pitch = (int16_t)(ctx->control.pitch * 10);
    state->ctrl_yaw = (int16_t)(ctx->control.yaw * 2);
    state->ctrl_thrust = (int16_t)((ctx->control.thrust + 100) / 2);
    state->battery_mv_div10 = ctx->battery_mv_div10;
    state->altitude_cm = ctx->altitude_cm;

    return ESP_OK;
}

drone_flight_state_t drone_controller_get_flight_state(const drone_controller_t *ctx)
{
    return ctx == NULL ? DRONE_FLIGHT_STATE_FAULT : ctx->state;
}
