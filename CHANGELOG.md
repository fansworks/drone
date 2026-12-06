# 更新日志

## [2026-12-06]

### 第二阶段：Tauri 遥控器应用

- 使用 `create-vue` 生成 Vue 3 + TypeScript 标准工程；
- 固定 Vite 5、TypeScript 5、Tailwind CSS 3.4.17；
- 新增 Element Plus、Tailwind CSS、lucide-vue-next、vue-echarts；
- 新增 Tauri v2 工程、Rust 命令、协议镜像、UDP 与 Mock 传输；
- 新增连接页、仪表盘、控制页、设置页与日志页；
- 新增 50ms 控制循环、虚拟摇杆、动作确认与急停按钮；
- 新增 Windows、Ubuntu、Android 构建脚本与 CI 工作流；
- 新增应用使用、构建、开发与协议对接中文文档；
- 将旧 APK 移入 `app/legacy/` 作为功能对照；
- 明确本阶段不做真机验证，不连接真实无人机。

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
