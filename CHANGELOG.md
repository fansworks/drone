# 更新日志

## [2026-12-06]

### 第一阶段：代码与文档迁移

- 新增 ESP-IDF C 工程骨架与 Kconfig 配置；
- 新增 `drone_core`、`drone_sensors`、`drone_hal`、`drone_transport` 四个组件；
- 迁移 8 字节控制包与 18 字节状态包协议；
- 新增飞控状态机、姿态融合、PID、混控与主机单元测试；
- 实现 WiFi UDP 与 BLE UART 静态迁移代码；
- 将 Sphinx 文档迁移为 `docs/` 下的 mdBook 中文文档；
- 新增迁移对照表、评审清单、人工接手指南与技术决策记录；
- 归档旧固件至 `firmware/legacy/`；
- 删除旧 Python 示例与 Sphinx 源文件；
- 明确本次不进行真机验证，硬件参数标记为待真机阶段确认。

## [2026-9-30]

- update to pydrone v1.1.
