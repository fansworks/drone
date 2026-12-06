---
name: pydrone-migrate-to-idf-c-mdbook-tauri
overview: 将现有 MicroPython pyDrone 仓库重构为符合社区规范的 ESP-IDF C 工程；文档迁移到 docs/ 下的 mdBook；APP 用 Tauri v2 + create-vue/Vue3 + Element Plus + Tailwind CSS 重建，支持 Windows、Ubuntu、Android，产物放入 build/app/<os>；功能验收通过后移除旧 Python 代码。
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
  - id: bootstrap-repo
    content: 建立 ESP-IDF 社区骨架与构建脚本
    status: pending
  - id: migrate-firmware-core
    content: 迁移飞控核心、传感器与协议定义
    status: pending
    dependencies:
      - bootstrap-repo
  - id: migrate-transports
    content: 实现 BLE UART 与 WiFi UDP 传输组件
    status: pending
    dependencies:
      - migrate-firmware-core
  - id: build-mdbook-docs
    content: 迁移 Sphinx 文档到 docs 下 mdBook
    status: pending
    dependencies:
      - bootstrap-repo
  - id: scaffold-tauri-app
    content: 用 create-vue 与 Tauri 搭建 app 工程
    status: pending
    dependencies:
      - bootstrap-repo
  - id: implement-app-ui
    content: 实现 Vue 遥控器界面与 Rust 控制命令
    status: pending
    dependencies:
      - scaffold-tauri-app
      - migrate-transports
  - id: ci-and-cleanup
    content: 接入三端产物并删除旧 Python 代码
    status: pending
    dependencies:
      - migrate-transports
      - build-mdbook-docs
      - implement-app-ui
---

## User Requirements

- 将现有四轴飞行器资料型仓库升级为符合开源社区规范的工程型仓库。
- 现有脚本示例的控制、校准、起飞、降落、急停、姿态调整与状态回传能力需要在新固件中完整保留。
- 固件侧需要面向 ESP32-S3 平台实现，能够直接驱动电机、LED、按键、IMU、气压计、电子罗盘与电池检测。
- 遥控通信需要同时覆盖无线局域网与蓝牙两种链路，保持现有数据格式和交互节奏。
- 文档需要迁移到 `docs/` 下，以章节化、可本地构建、可发布静态站点的书籍结构组织。
- 遥控器应用需要重构为跨平台形态，覆盖 Windows、Ubuntu 与 Android，并输出可安装程序到 `build/app/<os>`。
- 新遥控器界面需要提供连接管理、虚拟摇杆、动作按钮、实时姿态与电池状态展示、校准状态提示和基础设置。
- 迁移完成并通过验收后，旧 Python 代码可以移除。

## Product Overview

项目最终形态是一个围绕 pyDrone 四轴飞行器的完整开源工程：底层是可烧录到 ESP32-S3 的固件，中间是清晰的硬件、协议与开发文档，上层是跨平台遥控器应用。三个部分以统一协议契约解耦，便于独立开发、测试与发布。

## Core Features

- 固件功能：校准检测、起飞、降落、急停、姿态控制、状态回传、失联保护、低电量保护。
- 硬件驱动：四路电机 PWM、状态 LED、IMU、气压计、电子罗盘、电池 ADC、功能按键。
- 通信能力：无线局域网 AP 与 UDP 控制链路；蓝牙 UART 广播、连接与数据收发链路。
- 文档能力：快速开始、硬件说明、固件 API、协议规范、应用使用、构建发布与贡献指南。
- 应用能力：连接选择、虚拟摇杆、动作按钮、实时仪表、遥测曲线、设置项与运行日志。
- 工程能力：统一构建脚本、三端应用产物目录、主机单元测试、CI 校验、社区规范文件。

## Tech Stack Selection

- **固件**：ESP-IDF 5.x，C11，ESP32-S3，FreeRTOS，I2C，SPI，LEDC PWM，ADC，lwIP UDP，NimBLE GATT。
- **传感器**：QMI8658A IMU、SPA06-003 气压计、QMC5883P 电子罗盘、电池电压 ADC。
- **文档**：mdBook，书籍根目录为 `docs/`，静态输出目录为 `docs/book/`。
- **应用**：Tauri v2，Rust 侧负责平台能力与通信，前端基于 `create-vue` 生成的 Vite + Vue 3 + TypeScript 工程。
- **UI**：Element Plus 作为主要组件库，Tailwind CSS 作为辅助样式层，用于间距、响应式布局与微动效。
- **构建与 CI**：CMake，IDF 组件管理器，GitHub Actions，Windows、Ubuntu、Android 三端构建矩阵。
- **测试**：主机侧 C 单元测试用于协议编解码、PID 与混控；硬件侧使用人工飞行验收清单。

## Implementation Approach

采用“协议契约先行、固件能力对齐、应用与文档同步迁移”的策略。先从现有脚本中抽取稳定的数据结构与通信协议，形成固件 C 组件和遥控器 Rust/TypeScript 的共同契约；再按模块实现传感器、控制环、混控、传输和遥测；最后用新遥控器替代旧 APK，并把文档迁到 mdBook。

关键决策：

- 选择 ESP-IDF 而不是继续脚本运行时，是为了获得确定性的实时控制、官方驱动、分区与 OTA 扩展能力。
- 选择 NimBLE GATT 实现 BLE UART，是为了在 ESP32-S3 上降低蓝牙内存占用，同时保持现有 Nordic UART UUID。
- 选择 WiFi AP 加 UDP 作为第一优先级链路，是因为它跨 Windows、Ubuntu、Android 最容易验证；BLE 作为并行阶段目标，处理平台差异。
- 选择 `create-vue` 标准工程是为了减少自定义脚手架债务，便于升级 Vite、Vue 和 TypeScript 工具链。
- 选择 Element Plus 为主、Tailwind 为辅，是为了让遥控器控件专业统一，同时保留灵活布局与动效能力。
- 选择 `build/app/<os>` 作为产物目录，是为了让发布路径清晰；该目录生成物不进入源码版本库，只保留占位文件和说明。

性能与可靠性：

- 控制环目标 1kHz，姿态融合目标 200Hz，遥测发送 20Hz，与应用 50ms 周期保持兼容。
- 协议编解码固定处理 8 字节控制包和 18 字节状态包，复杂度为 O(1)，状态数组遍历为 O(9)。
- 传感器任务、控制任务、通信任务通过 FreeRTOS 队列解耦，避免在控制环中执行阻塞式 I2C、网络发送或日志刷屏。
- BLE 通知采用有界队列和节流，WiFi 使用非阻塞 socket，避免慢客户端拖垮控制任务。
- 失联超过阈值进入降级或迫降；低电量、校准未完成、传感器超时均需要状态机上锁。

## Implementation Notes

- 当前仓库没有任何飞控算法源码，也没有 `drone.py`；因此 C 侧不是逐行翻译，而是依据 `docs/manual/quickref.rst` 和示例行为重新实现等价能力。
- 现有示例明确使用：广播名 `pyDrone`、WiFi AP 无加密、UDP 端口 `2390`、飞控 IP `192.168.4.1`、8 字节控制包、18 字节状态包、50ms 发送周期；这些常量必须进入共享协议文档和单元测试。
- 现有文档存在 `takeoff` 与 `take_off`、`Drone` 与 `DRONE`、README 代码围栏缺失、`docs/conf.py` 版本滞后等不一致；迁移到 mdBook 时统一为 C API 命名和 v1.1 基线。
- 根目录 `.gitignore` 当前第 11 行直接忽略 `build/`，需要改写为忽略生成物但保留 `build/app/windows/`、`build/app/linux/`、`build/app/android/` 的占位文件。
- `docs/.gitignore` 当前忽略 `_build/`，需要改为忽略 mdBook 输出 `book/`。
- 现有 `firmware/*.bin` 和 `app/*.apk` 不应立即删除；先移动到 `firmware/legacy/` 或归档说明中，作为功能对照，待新固件和新应用验收后再清理。
- 日志使用 ESP-IDF 日志等级：开发阶段可输出传感器融合值和控制量，发布阶段默认关闭高频调试日志；不记录敏感信息，WiFi 当前为开放网络无密码。
- 为避免破坏性改动，旧 Python 文件先保留在迁移分支中作为对照，验收清单全部通过后再在独立提交中删除。

## Architecture Design

```mermaid
flowchart TB
  App["Tauri App Vue UI"] -->|"UDP 2390 or BLE UART"| Transport["Transport Layer"]
  Transport --> Protocol["Shared Protocol Codec"]
  Protocol --> Control["Flight Controller"]
  Control --> Sensors["Sensors and Battery"]
  Control --> Mixer["Motor Mixer and PWM"]
  Control --> Telemetry["Telemetry Encoder"]
  Telemetry --> Transport
  Docs["mdBook under docs"] --> Protocol
  Docs --> Control
  CI["GitHub Actions"] --> Firmware["ESP-IDF Firmware"]
  CI --> AppBuild["Windows Linux Android App Packages"]
```

分层说明：

- `components/drone_core`：飞控状态机、姿态解算、PID、混控、协议结构。
- `components/drone_sensors`：三类传感器与电池 ADC 驱动。
- `components/drone_transport`：WiFi UDP 与 BLE UART 两套传输实现。
- `main`：ESP-IDF 入口、Kconfig 读取、任务创建与看门狗。
- `app/src-tauri`：平台窗口、遥测命令、UDP 与 BLE 适配。
- `app/src`：Vue 遥控器界面与状态管理。
- `docs`：mdBook 文档与协议规范。

## Directory Structure

### Directory Structure Summary

本次改造会把资料型仓库重组为固件、应用、文档、测试、脚本和社区规范六大部分。下列路径基于当前仓库现状，所有新增、修改和删除文件均明确列出。

```text
drone/
├── CMakeLists.txt                         # [NEW] ESP-IDF 顶层 CMake 工程入口，声明项目名、最低版本和组件目录。
├── sdkconfig.defaults                     # [NEW] ESP32-S3、16MB Flash、WiFi、BLE、日志等级和分区表默认配置。
├── partitions.csv                         # [NEW] 16MB Flash 分区布局，预留 app、nvs、phy 和未来 OTA 空间。
├── dependencies.lock                      # [NEW] IDF 组件管理器锁定文件，保证第三方组件版本可复现。
├── main/
│   ├── CMakeLists.txt                     # [NEW] 主程序注册入口，声明依赖组件。
│   ├── Kconfig.projbuild                  # [NEW] 飞行模式、AP 名称、UDP 端口、BLE 名称、控制频率等配置。
│   └── main.c                             # [NEW] 初始化 NVS、网络、BLE、传感器、PWM，创建 FreeRTOS 任务。
├── components/
│   ├── drone_core/
│   │   ├── CMakeLists.txt                 # [NEW] 核心飞控组件构建脚本。
│   │   ├── include/drone_types.h          # [NEW] 姿态、控制量、状态、飞行模式等公共类型。
│   │   ├── include/drone_protocol.h       # [NEW] 8 字节控制包和 18 字节状态包编解码接口。
│   │   ├── include/drone_controller.h     # [NEW] 飞控状态机与 API：校准、起飞、降落、急停、控制、读状态。
│   │   ├── src/drone_protocol.c           # [NEW] 协议编解码、边界校验、大端或小端统一实现。
│   │   ├── src/drone_controller.c         # [NEW] 飞行模式、校准门限、状态切换与失效保护。
│   │   ├── src/attitude.c                 # [NEW] 基于 IMU、罗盘、气压数据的姿态融合。
│   │   ├── src/pid.c                      # [NEW] 可配置 PID 控制器，供姿态和高度控制复用。
│   │   └── src/mixer.c                    # [NEW] 四轴 X 型混控，输出四路 PWM 占空比。
│   ├── drone_sensors/
│   │   ├── CMakeLists.txt                 # [NEW] 传感器组件构建脚本。
│   │   ├── include/qmi8658a.h             # [NEW] QMI8658A IMU 初始化与读取接口。
│   │   ├── include/spa06_003.h            # [NEW] SPA06-003 气压计初始化与读取接口。
│   │   ├── include/qmc5883p.h             # [NEW] QMC5883P 电子罗盘初始化与读取接口。
│   │   ├── include/battery_adc.h          # [NEW] 电池电压采集与低电量判断接口。
│   │   ├── src/qmi8658a.c                 # [NEW] QMI8658A 驱动实现。
│   │   ├── src/spa06_003.c                # [NEW] SPA06-003 驱动实现。
│   │   ├── src/qmc5883p.c                 # [NEW] QMC5883P 驱动实现。
│   │   └── src/battery_adc.c              # [NEW] ADC 采样、滤波与电压换算。
│   ├── drone_hal/
│   │   ├── CMakeLists.txt                 # [NEW] 板级外设组件构建脚本。
│   │   ├── include/motor_pwm.h            # [NEW] 四路 LEDC PWM 电机接口。
│   │   ├── include/status_led.h           # [NEW] 充电、电源、校准、联网 LED 状态接口。
│   │   ├── include/button.h               # [NEW] 功能按键消抖与事件接口。
│   │   ├── src/motor_pwm.c                # [NEW] PWM 初始化、占空比更新与急停保护。
│   │   ├── src/status_led.c               # [NEW] LED 状态机与闪烁提示。
│   │   └── src/button.c                   # [NEW] 按键消抖与短按、长按事件。
│   └── drone_transport/
│       ├── CMakeLists.txt                 # [NEW] 通信组件构建脚本。
│       ├── include/drone_transport.h      # [NEW] 统一传输抽象，隔离 UDP 与 BLE 差异。
│       ├── include/wifi_udp.h             # [NEW] WiFi AP 与 UDP 接口。
│       ├── include/ble_uart.h             # [NEW] BLE GATT UART 接口。
│       ├── src/wifi_udp.c                 # [NEW] AP 启动、socket 绑定、非阻塞收发与对端管理。
│       └── src/ble_uart.c                 # [NEW] NimBLE 服务注册、广播、写入回调与通知发送。
├── tests/
│   ├── CMakeLists.txt                     # [NEW] 主机侧测试入口。
│   ├── test_protocol.c                    # [NEW] 验证控制包和状态包编解码与异常长度。
│   ├── test_pid.c                         # [NEW] 验证 PID 输出边界和积分限幅。
│   └── test_mixer.c                       # [NEW] 验证四电机混控边界与急停输出。
├── app/
│   ├── package.json                       # [NEW] create-vue 标准前端依赖与脚本。
│   ├── vite.config.ts                     # [NEW] Vite 配置，集成 Element Plus 按需引入。
│   ├── tsconfig.app.json                  # [NEW] 前端 TypeScript 应用配置。
│   ├── tsconfig.node.json                 # [NEW] 构建工具 TypeScript 配置。
│   ├── index.html                         # [NEW] Vite 入口页面。
│   ├── tailwind.config.ts                 # [NEW] Tailwind 主题、颜色和内容扫描配置。
│   ├── postcss.config.js                  # [NEW] Tailwind 与 PostCSS 集成配置。
│   ├── src/
│   │   ├── main.ts                        # [NEW] Vue 应用入口，注册 Element Plus 与样式。
│   │   ├── App.vue                        # [NEW] 应用外壳、顶部导航、侧栏或底部导航、状态栏。
│   │   ├── views/DashboardView.vue        # [NEW] 飞行仪表盘页面。
│   │   ├── views/ControlView.vue          # [NEW] 虚拟摇杆与动作按钮页面。
│   │   ├── views/ConnectionView.vue       # [NEW] WiFi 与 BLE 连接管理页面。
│   │   ├── views/SettingsView.vue         # [NEW] 飞行设置、告警阈值与日志级别页面。
│   │   ├── components/VirtualJoystick.vue # [NEW] 可复用虚拟摇杆组件。
│   │   ├── components/TelemetryCard.vue   # [NEW] 姿态、高度、电池和遥控量展示卡片。
│   │   ├── components/ConnectionPanel.vue # [NEW] 链路扫描、连接和状态提示组件。
│   │   ├── components/StatusBar.vue       # [NEW] 底部状态栏，显示链路、电量、时间。
│   │   ├── stores/flight.ts               # [NEW] 遥测与飞行状态集中管理。
│   │   ├── stores/connection.ts           # [NEW] 连接状态与链路类型管理。
│   │   ├── composables/useFlightCommands.ts # [NEW] 起飞、降落、急停、控制命令封装。
│   │   ├── composables/useTelemetry.ts    # [NEW] 遥测订阅、解码和节流刷新。
│   │   └── styles/tailwind.css            # [NEW] Tailwind 指令、主题变量和微动效样式。
│   ├── src-tauri/
│   │   ├── Cargo.toml                     # [NEW] Tauri Rust 侧依赖。
│   │   ├── tauri.conf.json                # [NEW] 窗口、打包、图标、平台与权限配置。
│   │   ├── build.rs                       # [NEW] Tauri 构建脚本。
│   │   ├── capabilities/default.json      # [NEW] 最小权限能力声明。
│   │   ├── icons/                         # [NEW] Windows、Linux、Android 应用图标。
│   │   ├── src/main.rs                    # [NEW] Tauri 主入口。
│   │   ├── src/lib.rs                     # [NEW] 应用构建器与插件注册。
│   │   ├── src/commands.rs                # [NEW] 连接、断开、发送控制、起飞、降落、急停命令。
│   │   ├── src/transport/mod.rs           # [NEW] Rust 传输抽象层。
│   │   ├── src/transport/udp.rs           # [NEW] UDP 2390 收发实现。
│   │   └── src/transport/ble.rs           # [NEW] Android 与桌面 BLE 适配层。
│   ├── scripts/build-windows.ps1          # [NEW] Windows 构建并复制产物到 build/app/windows。
│   ├── scripts/build-linux.sh             # [NEW] Ubuntu 构建并复制产物到 build/app/linux。
│   ├── scripts/build-android.sh           # [NEW] Android 构建并复制 APK 到 build/app/android。
│   ├── pyController_V1.1.0.apk            # [DELETE] 旧 Android APK，验收后删除。
│   └── overview.png                       # [MODIFY] 迁移为 docs/src/assets/app-overview.png 后删除。
├── docs/
│   ├── book.toml                          # [NEW] mdBook 配置，设置中文、标题、作者和输出目录。
│   ├── theme/custom.css                   # [NEW] 文档主题微调，突出代码块、提示框和表格。
│   ├── src/SUMMARY.md                     # [NEW] mdBook 章节目录。
│   ├── src/README.md                      # [NEW] 项目概览与新架构说明。
│   ├── src/quickstart.md                  # [NEW] 烧录、连接和第一次飞行流程。
│   ├── src/hardware/overview.md           # [NEW] 硬件资源、引脚与传感器说明。
│   ├── src/firmware/api.md                # [NEW] C API 与旧脚本 API 对照。
│   ├── src/firmware/build.md              # [NEW] ESP-IDF 环境、配置、编译和烧录说明。
│   ├── src/firmware/control.md            # [NEW] 校准、控制环、状态机与安全策略。
│   ├── src/protocols/control-packet.md    # [NEW] 8 字节控制包字段和按键位说明。
│   ├── src/protocols/state-packet.md      # [NEW] 18 字节状态包编码和单位说明。
│   ├── src/protocols/wifi-udp.md          # [NEW] WiFi AP 与 UDP 链路规范。
│   ├── src/protocols/ble-uart.md          # [NEW] BLE UART UUID、广播和通知规范。
│   ├── src/app/usage.md                   # [NEW] 遥控器页面、连接和操作说明。
│   ├── src/app/build.md                   # [NEW] Windows、Ubuntu、Android 构建与产物说明。
│   ├── src/development/testing.md         # [NEW] 单元测试、硬件验收和飞行安全检查。
│   ├── src/development/contributing.md    # [NEW] 贡献流程与代码规范。
│   ├── src/assets/                        # [NEW] 从 assets、hardware、docs/media 迁移的图片。
│   ├── index.rst                          # [DELETE] Sphinx 入口，迁移后删除。
│   ├── conf.py                            # [DELETE] Sphinx 配置，迁移后删除。
│   ├── make.bat                           # [DELETE] Sphinx Windows 构建脚本，迁移后删除。
│   ├── README.md                          # [DELETE] Sphinx 说明，迁移后删除。
│   ├── .gitignore                         # [MODIFY] 从忽略 _build 改为忽略 mdBook 的 book 输出。
│   ├── about/about.rst                    # [DELETE] 内容迁移到 docs/src/README.md 后删除。
│   ├── manual/quickref.rst                # [DELETE] 内容迁移到 API、控制和协议章节后删除。
│   └── media/                             # [DELETE] 图片迁移到 docs/src/assets 后删除。
├── firmware/
│   ├── legacy/README.md                   # [NEW] 说明旧固件仅用于对照，不作为新构建产物。
│   ├── v1.0(Discontinued)/01Studio-pyDrone-2022-06-22-1.bin # [MODIFY] 移动到 legacy 目录归档。
│   └── v1.1/01Studio-pyDrone-2026-9-9(with-code-2022-6-31).bin # [MODIFY] 移动到 legacy 目录归档。
├── build/
│   ├── firmware/README.md                 # [NEW] 说明固件产物由脚本生成，不提交二进制。
│   ├── app/README.md                      # [NEW] 说明 build/app/<os> 的目录约定和产物类型。
│   ├── app/windows/.gitkeep               # [NEW] 保留 Windows 产物目录，忽略实际 exe 与 msi。
│   ├── app/linux/.gitkeep                 # [NEW] 保留 Ubuntu 产物目录，忽略实际 deb 与 AppImage。
│   └── app/android/.gitkeep               # [NEW] 保留 Android 产物目录，忽略实际 APK。
├── scripts/
│   ├── build-firmware.sh                  # [NEW] 封装 idf.py set-target、build、flash、monitor。
│   ├── build-app.sh                       # [NEW] 按 windows、linux、android 参数调度三端构建脚本。
│   ├── build-docs.sh                      # [NEW] 封装 mdBook 构建与链接检查。
│   ├── run-host-tests.sh                  # [NEW] 配置并运行主机侧 C 单元测试。
│   └── package-release.sh                 # [NEW] 汇总固件、文档和应用产物到发布目录。
├── .github/workflows/
│   ├── ci.yml                             # [NEW] 提交触发格式检查、主机测试和文档构建。
│   ├── build-firmware.yml                 # [NEW] ESP-IDF 工具链构建固件并上传产物。
│   ├── build-app-windows.yml              # [NEW] Windows runner 构建 exe 与 msi 并复制到 build/app/windows。
│   ├── build-app-linux.yml                # [NEW] Ubuntu runner 构建 deb 与 AppImage 并复制到 build/app/linux。
│   ├── build-app-android.yml              # [NEW] Ubuntu runner 配置 Android SDK 并构建 APK 到 build/app/android。
│   └── docs.yml                           # [NEW] 构建 mdBook 并发布静态文档产物。
├── examples/                              # [DELETE] 全部旧 Python 示例在验收后删除。
├── assets/                                # [MODIFY] banner 图片保留，文档引用迁移到 docs/src/assets。
├── hardware/                              # [MODIFY] 硬件资料保留，文档引用改为新的 mdBook 路径。
├── .gitignore                             # [MODIFY] 增加 ESP-IDF、Tauri、mdBook 规则，并保留 build/app 目录占位。
├── README.md                              # [MODIFY] 重写为新架构、快速开始、目录结构和构建说明。
├── README_zh.md                           # [MODIFY] 与 README.md 同步为中文说明。
├── CHANGELOG.md                           # [MODIFY] 增加迁移版本记录，标注旧 Python 代码移除节点。
├── CONTRIBUTING.md                        # [NEW] 分支、提交、代码风格、测试和 PR 规范。
├── CODE_OF_CONDUCT.md                     # [NEW] 社区行为准则。
├── SECURITY.md                            # [NEW] 漏洞反馈与安全飞行提示。
└── LICENSE                                # [MODIFY] 保留并选择性补充第三方组件声明。
```

## Key Code Structures

```c
typedef struct {
    int16_t roll;
    int16_t pitch;
    int16_t yaw;
    int16_t thrust;
    uint8_t buttons;
    uint8_t reserved[3];
} drone_control_t;

typedef struct {
    int16_t roll_x100;
    int16_t pitch_x100;
    int16_t yaw_x100;
    int16_t ctrl_roll;
    int16_t ctrl_pitch;
    int16_t ctrl_yaw;
    int16_t ctrl_thrust;
    int16_t battery_mv_div10;
    int16_t altitude_cm;
} drone_state_t;

esp_err_t drone_protocol_decode_control(const uint8_t *buf, size_t len, drone_control_t *out);
esp_err_t drone_protocol_encode_state(const drone_state_t *state, uint8_t *buf, size_t buf_len, size_t *out_len);
```

## Design Style

采用深色科技仪表盘风格，以玻璃拟态卡片、清晰的信息层级和克制的青蓝色高光呈现“飞行控制台”气质。Element Plus 承担表单、按钮、开关、滑块、标签页、通知和对话框；Tailwind CSS 用于响应式栅格、间距、渐变背景和微动效。

## Page Planning

- **连接页**：顶部导航、连接状态条、WiFi 与 BLE 卡片、设备列表、连接日志；桌面显示左右分栏，Android 改为单列。
- **仪表盘页**：顶部导航、姿态姿态球、高度与电量指标卡、遥测列表、告警区域；数据刷新采用平滑数字过渡。
- **控制页**：顶部导航、虚拟摇杆、起飞降落急停按钮、动作确认弹窗、控制量实时反馈；急停按钮使用高对比红色。
- **设置页**：顶部导航、飞行模式、校准阈值、链路超时、日志等级、主题选项；修改项提供明确保存状态。

所有页面在桌面端使用顶部导航加左侧功能入口和底部状态栏；Android 端使用顶部标题、内容区和底部导航。界面在窄窗口下自动折叠侧栏，卡片改为单列，保证触控可操作区域不小于常见手指点击尺寸。