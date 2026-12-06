/**
 * @file drone_protocol.c
 * @brief 控制包与状态包编解码实现。
 *
 * 保持旧 MicroPython 示例的线上格式，便于后续 App 端低成本接入。
 */

#include <string.h>

#include "drone_protocol.h"

/** 将摇杆原始字节映射为 [-100, 100] 控制量。 */
static int16_t drone_protocol_map_stick(uint8_t raw)
{
    int16_t value;

    if (raw > DRONE_STICK_NEUTRAL_MIN && raw < DRONE_STICK_NEUTRAL_MAX) {
        return 0;
    }

    if (raw <= DRONE_STICK_NEUTRAL_MIN) {
        value = (int16_t)raw - (int16_t)DRONE_STICK_NEUTRAL_MIN;
    } else {
        value = (int16_t)raw - (int16_t)DRONE_STICK_NEUTRAL_MAX;
    }

    if (value < -100) {
        value = -100;
    } else if (value > 100) {
        value = 100;
    }
    return value;
}

/** 写入一个带 32768 偏移的 16 位值，高字节在前。 */
static void drone_protocol_write_biased(uint8_t *buf, int16_t value)
{
    uint16_t biased = (uint16_t)((int32_t)value + DRONE_STATE_BIAS);
    buf[0] = (uint8_t)(biased >> 8);
    buf[1] = (uint8_t)(biased & 0xFFU);
}

/** 读取一个带 32768 偏移的 16 位值。 */
static int16_t drone_protocol_read_biased(const uint8_t *buf)
{
    uint16_t biased = (uint16_t)(((uint16_t)buf[0] << 8) | buf[1]);
    return (int16_t)((int32_t)biased - DRONE_STATE_BIAS);
}

esp_err_t drone_protocol_decode_control(const uint8_t *buf, size_t len, drone_control_t *out)
{
    if (buf == NULL || out == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (len < DRONE_CONTROL_PACKET_SIZE) {
        return ESP_ERR_INVALID_SIZE;
    }

    memset(out, 0, sizeof(*out));
    memcpy(out->raw, buf, DRONE_CONTROL_PACKET_SIZE);

    out->roll = drone_protocol_map_stick(buf[1]);
    out->pitch = drone_protocol_map_stick(buf[2]);
    out->yaw = drone_protocol_map_stick(buf[3]);
    out->thrust = drone_protocol_map_stick(buf[4]);
    out->buttons = buf[5];

    return ESP_OK;
}

esp_err_t drone_protocol_encode_state(const drone_state_t *state, uint8_t *buf, size_t buf_len,
                                      size_t *out_len)
{
    const int16_t values[9] = {
        state->roll_x100,
        state->pitch_x100,
        state->yaw_x100,
        state->ctrl_roll,
        state->ctrl_pitch,
        state->ctrl_yaw,
        state->ctrl_thrust,
        state->battery_mv_div10,
        state->altitude_cm,
    };

    if (state == NULL || buf == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (buf_len < DRONE_STATE_PACKET_SIZE) {
        return ESP_ERR_INVALID_SIZE;
    }

    for (size_t i = 0; i < 9U; ++i) {
        drone_protocol_write_biased(&buf[i * 2U], values[i]);
    }

    if (out_len != NULL) {
        *out_len = DRONE_STATE_PACKET_SIZE;
    }
    return ESP_OK;
}

esp_err_t drone_protocol_decode_state(const uint8_t *buf, size_t len, drone_state_t *out)
{
    if (buf == NULL || out == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (len < DRONE_STATE_PACKET_SIZE) {
        return ESP_ERR_INVALID_SIZE;
    }

    out->roll_x100 = drone_protocol_read_biased(&buf[0]);
    out->pitch_x100 = drone_protocol_read_biased(&buf[2]);
    out->yaw_x100 = drone_protocol_read_biased(&buf[4]);
    out->ctrl_roll = drone_protocol_read_biased(&buf[6]);
    out->ctrl_pitch = drone_protocol_read_biased(&buf[8]);
    out->ctrl_yaw = drone_protocol_read_biased(&buf[10]);
    out->ctrl_thrust = drone_protocol_read_biased(&buf[12]);
    out->battery_mv_div10 = drone_protocol_read_biased(&buf[14]);
    out->altitude_cm = drone_protocol_read_biased(&buf[16]);

    return ESP_OK;
}
