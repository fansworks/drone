# 人工接手指南

## 当前交付状态

阶段一完成：

- ESP-IDF C 工程骨架；
- `drone_core`、`drone_sensors`、`drone_hal`、`drone_transport` 四个组件；
- 主机单元测试；
- mdBook 中文文档；
- 构建与 CI 脚本；
- 社区规范文件。

阶段一未完成且不在本次范围：

- 真机烧录；
- 硬件上电；
- 飞行验证；
- Tauri 遥控器应用。

## 如何继续

1. 阅读 [项目概览](../README.md) 与 [快速开始](../quickstart.md)；
2. 运行 `./scripts/run-host-tests.sh`；
3. 运行 `./scripts/build-firmware.sh build`；
4. 按 [评审清单](review-checklist.md) 检查代码；
5. 真机阶段先完成引脚与传感器校准；
6. 阶段二再实现 Tauri 应用。

## 已知限制

- 仓库中没有飞控算法源码，C 实现依据文档与示例行为重建；
- 姿态融合为互补滤波基线，未做真机调参；
- PID 与混控参数为静态默认值；
- WiFi AP 与 BLE 均未加密；
- 失联保护与低电量保护有状态入口，但阈值未真机标定；
- 旧 APK 保留用于功能对照，阶段二再删除。

## 原理图核对发现

从 `hardware/schematic/pydrone_v1.1_sch.pdf` 提取文本后发现：

- 网络标签包含 `I2C_SDA`、`I2C_SCL`；
- QMI8658A 附近出现 `I2C Add: 0x6a`；
- 电机驱动区域出现 `GPIO4`、`GPIO5`、`GPIO40`、`GPIO41`；
- `I2C_SCL/GPIO40` 与电机 `GPIO40` 标注存在复用疑点。

## 待真机阶段确认项

| 项目 | 当前处理 |
|---|---|
| I2C SDA/SCL GPIO | Kconfig 默认值，需复核 |
| 电机 PWM GPIO | 已按原理图文本设置部分默认值，需复核 |
| LED GPIO | Kconfig 默认值，需复核 |
| 电池 ADC 通道与分压比 | 静态假设，需标定 |
| QMI8658A 寄存器与量程 | 静态基线，需按数据手册确认 |
| SPA06-003 压力换算 | 静态基线，需校准 |
| QMC5883P 偏航修正 | 接口保留，未接入融合 |
| PID 参数 | 未调参 |
| 失联超时 | 未标定 |
| 低电量阈值 | 未标定 |

## 关键入口文件

| 路径 | 作用 |
|---|---|
| `main/main.c` | 初始化与任务编排 |
| `components/drone_core/include/` | 公共 API |
| `components/drone_core/src/` | 协议、状态机、PID、混控 |
| `components/drone_transport/src/` | WiFi UDP 与 BLE UART |
| `tests/` | 主机单元测试 |
| `docs/src/` | 中文文档源 |
