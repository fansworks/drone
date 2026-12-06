/**
 * @file test_protocol.c
 * @brief 协议编解码主机单元测试。
 */

#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "drone_protocol.h"

/** 验证 8 字节控制包映射规则。 */
static void test_decode_control(void)
{
    uint8_t packet[DRONE_CONTROL_PACKET_SIZE] = {0, 127, 50, 160, 255, 0x18, 0, 0};
    drone_control_t control;

    assert(drone_protocol_decode_control(packet, sizeof(packet), &control) == ESP_OK);
    assert(control.roll == 0);
    assert(control.pitch == -50);
    assert(control.yaw == 5);
    assert(control.thrust == 100);
    assert(control.buttons == DRONE_BUTTON_TAKE_OFF);
    assert(control.raw[5] == 0x18);
}

/** 验证 18 字节状态包往返一致。 */
static void test_state_roundtrip(void)
{
    drone_state_t input = {
        .roll_x100 = -1234,
        .pitch_x100 = 5678,
        .yaw_x100 = -18000,
        .ctrl_roll = -1000,
        .ctrl_pitch = 1000,
        .ctrl_yaw = -200,
        .ctrl_thrust = 50,
        .battery_mv_div10 = 380,
        .altitude_cm = 120,
    };
    uint8_t packet[DRONE_STATE_PACKET_SIZE] = {0};
    drone_state_t output;
    size_t written = 0;

    assert(drone_protocol_encode_state(&input, packet, sizeof(packet), &written) == ESP_OK);
    assert(written == DRONE_STATE_PACKET_SIZE);
    assert(drone_protocol_decode_state(packet, written, &output) == ESP_OK);
    assert(memcmp(&input, &output, sizeof(input)) == 0);
}

/** 验证异常长度与空指针。 */
static void test_invalid_arguments(void)
{
    uint8_t short_packet[4] = {0};
    drone_control_t control;
    drone_state_t state;

    assert(drone_protocol_decode_control(NULL, 8, &control) == ESP_ERR_INVALID_ARG);
    assert(drone_protocol_decode_control(short_packet, sizeof(short_packet), &control) ==
           ESP_ERR_INVALID_SIZE);
    assert(drone_protocol_encode_state(&state, short_packet, sizeof(short_packet), NULL) ==
           ESP_ERR_INVALID_SIZE);
}

int main(void)
{
    test_decode_control();
    test_state_roundtrip();
    test_invalid_arguments();
    return 0;
}
