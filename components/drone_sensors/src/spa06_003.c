/**
 * @file spa06_003.c
 * @brief SPA06-003 气压计驱动实现。
 *
 * 当前压力换算为静态迁移基线；真机阶段需按数据手册重新标定。
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "drone_sensor_bus.h"
#include "spa06_003.h"

static const char *TAG = "spa06_003";

#define SPA06_003_ADDR           (0x76)
#define SPA06_003_REG_PRESSURE   (0x28)
#define SPA06_003_I2C_TIMEOUT_MS (100)

static int32_t spa06_003_read_raw_pressure(void)
{
    uint8_t reg = SPA06_003_REG_PRESSURE;
    uint8_t data[3] = {0};

    esp_err_t err = i2c_master_write_read_device(drone_sensor_bus_port(), SPA06_003_ADDR, &reg, 1,
                                                 data, sizeof(data),
                                                 pdMS_TO_TICKS(SPA06_003_I2C_TIMEOUT_MS));
    if (err != ESP_OK) {
        return 0;
    }

    return ((int32_t)data[0] << 16) | ((int32_t)data[1] << 8) | data[2];
}

esp_err_t spa06_003_init(void)
{
    (void)TAG;
    return drone_sensor_bus_init();
}

esp_err_t spa06_003_read(int32_t *pressure_pa, int16_t *temperature_c100)
{
    if (pressure_pa == NULL || temperature_c100 == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    /* 静态迁移基线：原始值除以 100 作为 Pa；真机阶段需按校准系数替换。 */
    *pressure_pa = spa06_003_read_raw_pressure() / 100;
    *temperature_c100 = 0;
    return ESP_OK;
}
