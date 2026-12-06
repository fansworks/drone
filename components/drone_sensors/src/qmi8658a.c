/**
 * @file qmi8658a.c
 * @brief QMI8658A IMU 驱动实现。
 *
 * 当前寄存器地址和换算系数为静态迁移基线；真机阶段需按数据手册确认。
 */

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "drone_sensor_bus.h"
#include "qmi8658a.h"

static const char *TAG = "qmi8658a";

#define QMI8658A_ADDR            (0x6A)
#define QMI8658A_REG_WHO_AM_I    (0x00)
#define QMI8658A_REG_DATA        (0x0B)
#define QMI8658A_EXPECTED_ID     (0x05)
#define QMI8658A_I2C_TIMEOUT_MS  (100)

static int16_t qmi8658a_to_i16(const uint8_t *buf)
{
    return (int16_t)(((uint16_t)buf[1] << 8) | buf[0]);
}

esp_err_t qmi8658a_init(void)
{
    uint8_t reg = QMI8658A_REG_WHO_AM_I;
    uint8_t id = 0;

    esp_err_t err = drone_sensor_bus_init();
    if (err != ESP_OK) {
        return err;
    }

    err = i2c_master_write_read_device(drone_sensor_bus_port(), QMI8658A_ADDR, &reg, 1, &id, 1,
                                       pdMS_TO_TICKS(QMI8658A_I2C_TIMEOUT_MS));
    if (err != ESP_OK) {
        return err;
    }

    if (id != QMI8658A_EXPECTED_ID) {
        ESP_LOGW(TAG, "WHO_AM_I=0x%02X，与默认值 0x%02X 不同，需真机阶段确认", id,
                 QMI8658A_EXPECTED_ID);
    }
    return ESP_OK;
}

esp_err_t qmi8658a_read(drone_vector3_t *accel, drone_vector3_t *gyro)
{
    uint8_t reg = QMI8658A_REG_DATA;
    uint8_t data[12] = {0};

    if (accel == NULL || gyro == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t err = i2c_master_write_read_device(drone_sensor_bus_port(), QMI8658A_ADDR, &reg, 1,
                                                 data, sizeof(data),
                                                 pdMS_TO_TICKS(QMI8658A_I2C_TIMEOUT_MS));
    if (err != ESP_OK) {
        return err;
    }

    accel->x = qmi8658a_to_i16(&data[0]);
    accel->y = qmi8658a_to_i16(&data[2]);
    accel->z = qmi8658a_to_i16(&data[4]);
    gyro->x = qmi8658a_to_i16(&data[6]);
    gyro->y = qmi8658a_to_i16(&data[8]);
    gyro->z = qmi8658a_to_i16(&data[10]);
    return ESP_OK;
}
