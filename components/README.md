# 组件分层说明

本目录存放 ESP-IDF 自定义组件。阶段一按职责拆分为四层：

| 组件 | 职责 | 是否依赖 ESP-IDF |
|---|---|---|
| `drone_core` | 公共类型、协议编解码、状态机、姿态融合、PID、混控 | 仅依赖 `esp_err_t` 类型，便于主机测试 |
| `drone_sensors` | IMU、气压计、电子罗盘、电池 ADC 驱动 | 是 |
| `drone_hal` | 电机 PWM、状态 LED、功能按键 | 是 |
| `drone_transport` | WiFi UDP 与 BLE UART 传输 | 是 |

## 扩展约定

- 公共头文件放在各组件的 `include/` 目录，私有实现放在 `src/`。
- 所有公共 API 使用 `drone_` 前缀。
- 错误码统一使用 `esp_err_t`。
- 新增组件必须在本文件中补充职责与依赖关系。
- 硬件参数无法确定时，写入 Kconfig 并在中文文档中标注“待真机阶段确认”。
