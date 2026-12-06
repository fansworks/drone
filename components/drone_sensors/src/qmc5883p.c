/**
 * @file qmc5883p.c
 * @brief QMC5883P 电子罗盘驱动实现。
 *
 * 当前版本只读取原始值，姿态融合中的偏航修正留待真机阶段完成。
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "drone_sensor_bus.h"
#include "qmc5883p.h"

#define QMC5883P_ADDR           (0x2E)
#define QMC5883P_REG_DATA       (0x00)
#define QMC5883P_I2C_TIMEOUT_MS (100)

static int16_t qmc5883p_to_i16(const uint8_t *buf)
{
    return (int16_t)(((uint16_t)buf[1] << 8) | buf[0]);
}

esp_err_t qmc5883p_init(void)
{
    return drone_sensor_bus_init();
}

esp_err_t qmc5883p_read(drone_vector3_t *mag)
{
    uint8_t reg = QMC5883P_REG_DATA;
    uint8_t data[6] = {0};

    if (mag == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t err = i2c_master_write_read_device(drone_sensor_bus_port(), QMC5883P_ADDR, &reg, 1,
                                                 data, sizeof(data),
                                                 pdMS_TO_TICKS(QMC5883P_I2C_TIMEOUT_MS));
    if (err != ESP_OK) {
        return err;
    }

    mag->x = qmc5883p_to_i16(&data[0]);
    mag->y = qmc5883p_to_i16(&data[2]);
    mag->z = qmc5883p_to_i16(&data[4]);
    return ESP_OK;
}
