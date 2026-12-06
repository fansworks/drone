# 遥控器应用（阶段二占位）

阶段一不实现 Tauri 应用，仅保留旧应用界面对照。

![旧应用界面](assets/app-overview.png)

## 阶段二目标

- 跨平台：Windows、Ubuntu、Android；
- 连接管理：WiFi UDP 与 BLE UART；
- 控制页：虚拟摇杆、起飞、降落、急停；
- 仪表盘：姿态、高度、电池、遥控量；
- 设置页：飞行模式、告警阈值、日志等级；
- 日志页：连接与控制事件记录。

## 阶段二技术栈

- Tauri v2；
- Vite + Vue 3 + TypeScript（基于 `create-vue`）；
- Element Plus 为主组件库；
- Tailwind CSS 为辅助样式层。

详细构建约定见 [应用构建约定](build.md)。
