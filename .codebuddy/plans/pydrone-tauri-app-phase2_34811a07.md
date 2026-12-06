---
name: pydrone-tauri-app-phase2
overview: 制定第二阶段可行实施方案：基于 Tauri v2 与 create-vue 构建跨平台遥控器应用，使用 Vue 3 + TypeScript + Element Plus + Tailwind CSS，对接第一阶段 8 字节控制包/18 字节状态包协议，支持 Windows、Ubuntu、Android，并将安装包输出到 build/app/<os>；延续中文注释/文档要求，默认不做真机验证。
design:
  architecture:
    framework: vue
  styleKeywords:
    - 玻璃拟态
    - 科技蓝
    - 深色仪表盘
    - 流畅微动效
    - 专业遥控器
  fontSystem:
    fontFamily: 思源黑体
    heading:
      size: 24px
      weight: 600
    subheading:
      size: 16px
      weight: 500
    body:
      size: 14px
      weight: 400
  colorSystem:
    primary:
      - "#0EA5E9"
      - "#2563EB"
      - "#7C3AED"
    background:
      - "#0B1220"
      - "#111827"
      - "#1E293B"
    text:
      - "#F8FAFC"
      - "#CBD5E1"
      - "#94A3B8"
    functional:
      - "#22C55E"
      - "#F59E0B"
      - "#EF4444"
      - "#38BDF8"
todos:
  - id: scaffold-tauri-vue
    content: 搭建 create-vue 和 Tauri 工程骨架
    status: completed
  - id: implement-rust-core
    content: 实现协议编解码、UDP 与 Tauri 命令
    status: completed
    dependencies:
      - scaffold-tauri-vue
  - id: implement-vue-ui
    content: 实现遥控器界面、状态管理和遥测展示
    status: completed
    dependencies:
      - scaffold-tauri-vue
      - implement-rust-core
  - id: integrate-ble-build
    content: 接入 BLE 适配、三端构建脚本和 CI
    status: completed
    dependencies:
      - implement-rust-core
      - implement-vue-ui
  - id: docs-acceptance-cleanup
    content: 补齐中文文档、安装包验收和旧 APK 清理
    status: completed
    dependencies:
      - integrate-ble-build
---

## User Requirements

- 给出第二阶段“基于 Tauri 重构遥控器应用”的可执行实施方案，不要求立即执行。
- 继续沿用第一阶段约定：本次不做真机验证，不连接真实无人机，不执行飞行测试。
- 应用需基于 `create-vue` 生成标准前端工程，使用 Vite 5、Vue 3、TypeScript、Element Plus 为主组件库、Tailwind CSS 为辅助样式层。
- 应用至少支持 Windows、Ubuntu、Android，构建后的可安装程序放入 `build/app/windows`、`build/app/linux`、`build/app/android`。
- 所有新增代码需结构清晰，包含中文注释；所有交付文档需为中文，便于后续人工接手和 review。
- 项目组织架构继续符合社区规范，不提交构建产物。

## Product Overview

第二阶段交付一个跨平台遥控器应用：通过 WiFi UDP 或 BLE UART 与飞控协议对接，提供连接管理、虚拟摇杆、动作按钮、实时遥测、告警提示、设置和日志。UDP 为全平台 MVP 基线，BLE 为增强能力，不得阻塞 UDP 版本安装包产出。

## Core Features

- 连接管理：UDP 目标地址配置、模拟设备模式、BLE 扫描与连接状态展示。
- 遥控控制：虚拟摇杆、起飞、降落、急停、预留动作、50ms 周期控制包发送。
- 遥测展示：姿态角、高度、电池、遥控器控制量、低电量与失联告警。
- 本地验证：Rust 协议单测、UDP 回环模拟、Vue 构建检查、Tauri 配置校验。
- 三端交付：Windows、Ubuntu、Android 构建脚本与 CI 工作流。

## Tech Stack Selection

- 桌面与移动端壳层：Tauri v2。
- 前端脚手架：`create-vue` 生成 Vite 5 + Vue 3 + TypeScript + Pinia + Vue Router 标准项目。
- UI：Element Plus 为主，Tailwind CSS 3.4.17 为辅；`tailwind-merge`、`tailwindcss-animate`、PostCSS 8.5、autoprefixer。
- 图标与图表：`lucide-vue-next`；遥测曲线可选 `vue-echarts`。
- Rust：Tauri commands、协议编解码、UDP 传输、BLE 平台适配、事件推送与状态管理。
- 文档：继续沿用 `docs/` 下 mdBook 中文文档。
- 测试：Rust `cargo test`、前端 `vue-tsc --noEmit`、`npm run build`、Tauri 配置校验。

## Implementation Approach

采用“协议契约镜像、UDP 先行、BLE 适配分层、界面状态集中管理”的策略。

关键决策：

- 不把第一阶段 C 组件直接编译进 App：App 运行在 Windows、Ubuntu、Android，不应依赖 ESP-IDF；以 `docs/src/protocols/` 为唯一契约，在 Rust 侧实现镜像编解码。
- UDP 作为 MVP：跨平台最容易验证，可通过本机模拟设备完成无真机验收。
- BLE 分层：Windows/Linux 使用 Rust BLE 库或等价适配，Android 通过 Tauri Android 插件或 JNI 适配；BLE 失败时应用仍可使用 UDP。
- 控制周期固定 50ms：与第一阶段协议一致；遥测 UI 刷新节流到 20Hz，避免高频状态更新导致 Vue 过度重绘。
- 模拟模式内置：提供本地 UDP 模拟设备，便于无无人机环境下验证界面、协议和日志。
- 安全交互：起飞需二次确认，急停按钮高对比常驻，失联与低电量显式告警。

性能与可靠性：

- 协议编解码复杂度为 O(1)，状态包字段固定 9 个。
- Rust 后台任务负责收发，UI 只消费节流后的快照。
- 控制包发送失败不崩溃，记录到日志并更新连接状态。
- BLE 与 UDP 适配器通过统一 trait 或接口隔离，平台差异不进入 UI 层。

## Implementation Notes

- `app/` 当前只有 `README.md`、旧 APK 与截图；阶段二将在此目录创建标准工程。
- `create-vue` 生成后需固定 Vite 5、TypeScript 5、`verbatimModuleSyntax=false`，并配置 `server.host='0.0.0.0'`、`allowedHosts=true`。
- Tailwind 作为辅助样式，不替代 Element Plus 表单、按钮、开关、弹窗等核心控件。
- 协议常量必须与 `components/drone_core/include/drone_types.h` 和协议文档一致：控制包 8 字节、状态包 18 字节、偏移 32768。
- 控制包 `byte[0]`、`byte[6]`、`byte[7]` 旧示例未定义，App 默认写 0，不做语义扩展。
- 不提交 `node_modules`、`target`、`dist`、`src-tauri/gen`、`build/app/<os>` 中的实际安装包。
- 当前环境不一定具备 Android SDK、Windows 打包环境和 Linux deb/AppImage 工具链；构建脚本必须给中文失败提示。
- 旧 APK 在阶段二验收前保留用于对照；验收后按文档策略删除或归档到 `firmware/legacy` 类似的归档位置。

## Architecture Design

```mermaid
flowchart TB
  VueUI[Vue 遥控器界面] --> Pinia[Pinia 状态仓库]
  Pinia --> Commands[Tauri Commands]
  Commands --> Protocol[Rust 协议编解码]
  Commands --> Transport[传输抽象层]
  Transport --> UDP[UDP 传输]
  Transport --> BLE[BLE 平台适配]
  Transport --> Mock[本地模拟设备]
  Protocol --> Events[Tauri 事件推送]
  Events --> Pinia
  Build[三端构建脚本与 CI] --> Packages[build/app 产物]
  Docs[中文应用文档] --> VueUI
```

分层说明：

- `app/src`：Vue 页面、组件、状态仓库与组合式函数。
- `app/src-tauri`：Rust 命令、协议、传输、平台能力和打包配置。
- `app/scripts`：三端构建脚本与本地模拟设备脚本。
- `docs/src/app`：使用、开发、构建、协议对接与接手文档。
- `.github/workflows`：三端应用构建工作流。

## Directory Structure

```text
app/
├── README.md                         # [MODIFY] 从占位说明改为应用开发入口说明。
├── package.json                      # [NEW] create-vue 标准前端依赖与脚本。
├── index.html                        # [NEW] Vite HTML 入口。
├── vite.config.ts                    # [NEW] Vite 配置，host、allowedHosts 与插件。
├── tsconfig.app.json                 # [NEW] 前端 TypeScript 配置，verbatimModuleSyntax=false。
├── tsconfig.node.json                # [NEW] 构建工具 TypeScript 配置。
├── tailwind.config.ts                # [NEW] Tailwind 主题、内容扫描与动效配置。
├── postcss.config.js                 # [NEW] Tailwind 与 autoprefixer 集成。
├── src/
│   ├── main.ts                       # [NEW] Vue 入口，注册 Element Plus、Pinia、Router。
│   ├── App.vue                       # [NEW] 应用外壳、固定导航、全局状态栏。
│   ├── router/index.ts               # [NEW] 页面路由与移动端导航映射。
│   ├── views/DashboardView.vue       # [NEW] 姿态、高度、电池与告警仪表盘。
│   ├── views/ControlView.vue         # [NEW] 虚拟摇杆、动作按钮与确认弹窗。
│   ├── views/ConnectionView.vue      # [NEW] UDP 配置、BLE 扫描、连接状态。
│   ├── views/SettingsView.vue        # [NEW] 飞行设置、告警阈值、日志等级。
│   ├── views/LogsView.vue            # [NEW] 连接、命令、错误与安全事件日志。
│   ├── components/VirtualJoystick.vue# [NEW] 可复用虚拟摇杆组件。
│   ├── components/TelemetryCard.vue  # [NEW] 遥测卡片与数字动效。
│   ├── components/ConnectionPanel.vue# [NEW] 连接配置与链路状态组件。
│   ├── components/StatusBar.vue      # [NEW] 底部或顶部状态栏。
│   ├── stores/flight.ts              # [NEW] 遥测、告警、飞行状态集中管理。
│   ├── stores/connection.ts          # [NEW] 链路类型、地址、连接状态管理。
│   ├── stores/logs.ts                # [NEW] 结构化运行日志。
│   ├── composables/useFlightCommands.ts # [NEW] 起飞、降落、急停、控制命令封装。
│   ├── composables/useTelemetry.ts   # [NEW] Tauri 事件订阅、节流与解码。
│   ├── types/protocol.ts             # [NEW] 前端协议数据结构与显示换算。
│   └── styles/tailwind.css           # [NEW] Tailwind 指令、主题变量和微动效。
├── src-tauri/
│   ├── Cargo.toml                    # [NEW] Tauri、serde、tokio、UDP 与 BLE 依赖。
│   ├── tauri.conf.json               # [NEW] 窗口、打包、版本、图标与平台配置。
│   ├── build.rs                      # [NEW] Tauri 构建脚本。
│   ├── capabilities/default.json     # [NEW] 最小权限能力声明。
│   ├── icons/                        # [NEW] Windows、Linux、Android 图标。
│   ├── src/main.rs                   # [NEW] Tauri 主入口。
│   ├── src/lib.rs                    # [NEW] Builder、插件注册与命令注册。
│   ├── src/commands.rs               # [NEW] 连接、断开、控制、动作、设置命令。
│   ├── src/state.rs                  # [NEW] 应用共享状态与连接状态。
│   ├── src/error.rs                  # [NEW] 统一错误类型与前端错误映射。
│   ├── src/protocol/mod.rs           # [NEW] 8 字节控制包与 18 字节状态包 Rust 镜像。
│   ├── src/transport/mod.rs          # [NEW] 传输抽象 trait 与统一调度。
│   ├── src/transport/udp.rs          # [NEW] UDP socket、发送周期与接收任务。
│   ├── src/transport/ble.rs          # [NEW] BLE 平台适配接口与能力检测。
│   └── src/transport/mock.rs         # [NEW] 本地模拟设备，供无真机验证使用。
├── scripts/
│   ├── build-windows.ps1             # [NEW] Windows 构建并复制到 build/app/windows。
│   ├── build-linux.sh                # [NEW] Ubuntu 构建并复制到 build/app/linux。
│   ├── build-android.sh              # [NEW] Android 构建并复制到 build/app/android。
│   └── mock-udp-device.mjs           # [NEW] 本地 UDP 模拟飞控，发送测试状态包。
├── pyController_V1.1.0.apk           # [MODIFY] 验收后删除或移入归档。
└── overview.png                      # [MODIFY] 验收后可删除，文档已复制备份。

docs/src/app/
├── usage.md                          # [MODIFY] 从占位改为真实应用使用说明。
├── build.md                          # [MODIFY] 从占位改为三端构建说明。
├── development.md                    # [NEW] 应用开发、调试与模拟模式说明。
└── protocol-integration.md           # [NEW] Rust 协议镜像与固件协议对接说明。

.github/workflows/
├── build-app-windows.yml             # [NEW] Windows 构建并上传产物。
├── build-app-linux.yml               # [NEW] Ubuntu 构建并上传产物。
└── build-app-android.yml             # [NEW] Android SDK 构建并上传 APK。

build/app/README.md                   # [MODIFY] 更新为实际产物命名与复制规则。
CHANGELOG.md                          # [MODIFY] 增加第二阶段应用交付记录。
README.md                             # [MODIFY] 增加应用构建与使用入口。
README_zh.md                          # [MODIFY] 与 README.md 同步。
```

## Key Code Structures

```ts
export interface TelemetrySnapshot {
  rollDeg: number;
  pitchDeg: number;
  yawDeg: number;
  controlRoll: number;
  controlPitch: number;
  controlYaw: number;
  controlThrust: number;
  batteryVolt: number;
  altitudeMeter: number;
  linked: boolean;
}
```

Rust 侧关键接口：

- `encode_control_packet`：把前端控制量编码为 8 字节线上包。
- `decode_state_packet`：把 18 字节状态包解析为遥测快照。
- `Transport` trait：统一 `send_control`、`recv_state`、`connect`、`disconnect`。
- Tauri commands：`connect_udp`、`disconnect`、`send_control`、`send_action`、`start_mock`、`stop_mock`。

## Acceptance Criteria

- `npm install`、`npm run build`、`vue-tsc --noEmit` 全部通过。
- `cargo test` 通过，覆盖控制包编码、状态包解码、按键位和异常长度。
- Tauri 配置校验通过；具备工具链时 `tauri build` 通过。
- Windows、Ubuntu、Android 构建脚本将产物复制到 `build/app/<os>`。
- 中文文档覆盖使用、开发、构建、协议对接、测试与接手。
- 未连接真实无人机，未执行飞行验证。
- 构建产物不提交到 Git。
- 旧 APK 按文档完成保留、归档或删除。

## 设计风格

采用深色科技仪表盘风格，以玻璃拟态卡片、科技蓝高光、细致边框和流畅微动效呈现“飞行控制台”体验。Element Plus 提供按钮、开关、弹窗、输入框、标签页、通知和表单能力；Tailwind CSS 负责响应式栅格、间距、渐变、模糊背景和动效辅助。

## 页面规划

- 连接页：顶部导航、连接状态条、UDP 配置区、BLE 卡片、设备列表、连接日志；桌面双栏，Android 单列。
- 仪表盘页：姿态数据卡、高度与电池指标、遥测曲线、告警区域；数字变化采用平滑过渡。
- 控制页：虚拟摇杆、起飞/降落按钮、常驻急停按钮、动作确认弹窗、控制量实时反馈。
- 设置页：飞行模式、目标地址、告警阈值、日志等级、主题开关；修改后明确显示保存状态。
- 日志页：时间、级别、链路、命令、结果字段；支持筛选与清空。

桌面端使用固定顶部导航和左侧功能入口，内容区留出顶部间距；Android 端使用固定底部导航，内容区留出底部间距。触控目标不小于常见手指点击尺寸。