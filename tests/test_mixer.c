/**
 * @file test_mixer.c
 * @brief 四轴混控主机单元测试。
 */

#include <assert.h>
#include <stdint.h>

#include "mixer.h"

/** 验证中位摇杆时四路输出等于基础油门。 */
static void test_neutral(void)
{
    drone_control_t control = {0};
    uint16_t out[4] = {0};

    assert(drone_mixer_mix(&control, 350, out) == ESP_OK);
    for (int i = 0; i < 4; ++i) {
        assert(out[i] == 350);
    }
}

/** 验证满横滚时左右电机差值符合静态混控公式。 */
static void test_full_roll(void)
{
    drone_control_t control = {0};
    uint16_t out[4] = {0};

    control.roll = 100;
    assert(drone_mixer_mix(&control, 300, out) == ESP_OK);
    assert(out[0] == 800);
    assert(out[1] == 0);
    assert(out[2] == 800);
    assert(out[3] == 0);
}

/** 验证参数错误。 */
static void test_invalid(void)
{
    drone_control_t control = {0};
    uint16_t out[4] = {0};

    assert(drone_mixer_mix(NULL, 300, out) == ESP_ERR_INVALID_ARG);
    assert(drone_mixer_mix(&control, 1001, out) == ESP_ERR_INVALID_ARG);
}

int main(void)
{
    test_neutral();
    test_full_roll();
    test_invalid();
    return 0;
}
