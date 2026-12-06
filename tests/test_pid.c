/**
 * @file test_pid.c
 * @brief PID 控制器主机单元测试。
 */

#include <assert.h>
#include <math.h>

#include "pid.h"

/** 验证输出限幅。 */
static void test_output_clamp(void)
{
    drone_pid_t pid;
    float output;

    drone_pid_init(&pid, 2.0f, 0.0f, 0.0f, -10.0f, 10.0f, -5.0f, 5.0f);
    output = drone_pid_update(&pid, 100.0f, 0.01f);
    assert(output == 5.0f);

    output = drone_pid_update(&pid, -100.0f, 0.01f);
    assert(output == -5.0f);
}

/** 验证积分限幅后不会无限增长。 */
static void test_integral_clamp(void)
{
    drone_pid_t pid;
    float output;

    drone_pid_init(&pid, 0.0f, 1.0f, 0.0f, -2.0f, 2.0f, -100.0f, 100.0f);
    for (int i = 0; i < 100; ++i) {
        output = drone_pid_update(&pid, 1.0f, 0.1f);
    }
    assert(fabsf(output - 2.0f) < 0.0001f);
}

int main(void)
{
    test_output_clamp();
    test_integral_clamp();
    return 0;
}
