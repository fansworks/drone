/**
 * @file drone_sensor_bus.c
 * @brief 共享 I2C 总线初始化实现。
 *
 * 三颗传感器共用同一条 I2C 总线，避免重复安装驱动。
 */

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "drone_sensor_bus.h"

static const char *TAG = "drone_i2c";
static bool s_bus_ready = false;

esp_err_t drone_sensor_bus_init(void)
{
    if (s_bus_ready) {
        return ESP_OK;
    }

    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = CONFIG_DRONE_I2C_SDA_GPIO,
        .scl_io_num = CONFIG_DRONE_I2C_SCL_GPIO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = CONFIG_DRONE_I2C_FREQ_HZ,
    };

    esp_err_t err = i2c_param_config(I2C_NUM_0, &conf);
    if (err != ESP_OK) {
        return err;
    }

    err = i2c_driver_install(I2C_NUM_0, I2C_MODE_MASTER, 0, 0, 0);
    if (err != ESP_OK) {
        return err;
    }

    s_bus_ready = true;
    ESP_LOGI(TAG, "I2C 总线初始化完成，SDA=%d SCL=%d", conf.sda_io_num, conf.scl_io_num);
    return ESP_OK;
}

i2c_port_t drone_sensor_bus_port(void)
{
    return I2C_NUM_0;
}
