/**
 * @file drone_sensor_bus.h
 * @brief 传感器共用 I2C 总线接口。
 */

#ifndef DRONE_SENSOR_BUS_H
#define DRONE_SENSOR_BUS_H

#include "driver/i2c.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief 初始化共享 I2C 主设备总线。重复调用不会重复安装驱动。 */
esp_err_t drone_sensor_bus_init(void);

/** @brief 获取共享 I2C 端口号。 */
i2c_port_t drone_sensor_bus_port(void);

#ifdef __cplusplus
}
#endif

#endif /* DRONE_SENSOR_BUS_H */
