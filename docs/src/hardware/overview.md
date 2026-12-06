# 硬件说明

![硬件正面](assets/hardware-v1.1-front.png)

![硬件背面](assets/hardware-v1.1-back.png)

## 硬件资源

| 类别 | 资源 |
|---|---|
| 主控 | ESP32-S3-WROOM-1（N16R8，16MB Flash，8MB RAM），WiFi/BLE |
| 电机 | 4 x 716 空心杯电机 |
| 传感器 | QMI8658A IMU、SPA06-003 气压计、QMC5883P 电子罗盘 |
| LED | 充电（橙）、电源（红）、校准（蓝）、联网（绿） |
| 按键 | 复位键 + 功能键 |
| 接口 | TYPE-C 下载/供电、2x8Pin 2.0mm 扩展排母 |
| 电池 | 400mAh / 3.7V 锂电池，板载充电 |

## 原理图核对结果

阶段一使用 `pdftotext` 从 `hardware/schematic/pydrone_v1.1_sch.pdf` 提取文本，得到以下线索：

- 出现网络标签 `I2C_SDA`、`I2C_SCL`；
- QMI8658A 附近出现 `I2C Add: 0x6a`；
- 电机驱动区域出现 `GPIO4`、`GPIO5`、`GPIO40`、`GPIO41`；
- 原理图文本中同时出现 `I2C_SCL/GPIO40` 与电机 `GPIO40` 标注，存在复用疑点。

因此当前 Kconfig 默认值仅作为静态迁移基线，不能视为已验证引脚表。真机阶段必须逐项复核：

- I2C SDA/SCL 实际 GPIO；
- 四路电机 PWM 实际 GPIO；
- 四颗 LED 实际 GPIO；
- 电池分压比例与 ADC 通道；
- 传感器 I2C 地址与量程。

所有未确认项记录在 [人工接手指南](../development/handoff.md)。
