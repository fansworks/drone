---
name: pydrone-migrate-to-idf-c-mdbook-tauri
overview: 修订为两阶段实施：本次只执行阶段一，将现有 Python 示例与 Sphinx 文档迁移为 ESP-IDF C 工程和 mdBook 中文文档，强调清晰代码、中文注释、完整中文交付文档与人工接手/review 清单；Tauri 跨平台 APP 整体延后到阶段二，不纳入本次 todo。
todos:
  - id: bootstrap-repo
    content: 使用 [subagent:code-explorer] 核对迁移目标并建立 ESP-IDF 骨架
    status: completed
  - id: migrate-firmware-core
    content: 实现飞控核心、传感器 HAL、协议编解码和主机测试
    status: completed
    dependencies:
      - bootstrap-repo
  - id: migrate-transports
    content: 实现 BLE UART 和 WiFi UDP 传输组件
    status: completed
    dependencies:
      - migrate-firmware-core
  - id: build-mdbook-docs
    content: 使用 [skill:pdf] 迁移 mdBook 中文 docs 与审阅文档
    status: completed
    dependencies:
      - bootstrap-repo
      - migrate-firmware-core
      - migrate-transports
  - id: phase1-acceptance-cleanup
    content: 执行阶段一验收、归档旧固件并删除旧 Python
    status: completed
    dependencies:
      - build-mdbook-docs
---

## User Requirements

- 将当前资料型仓库升级为规范工程仓库，并完成第一阶段代码与中文文档迁移。
- 本次仅做迁移工作，不进行真机烧录、上电、飞行或硬件验收；完成标准以静态编译、主机单元测试、中文文档与代码审阅为准。
- 第一阶段只覆盖固件代码迁移、通信协议落地、文档体系迁移与静态验收清理。
- 基于现有示例恢复四轴控制能力：校准检测、起飞、降落、急停、姿态控制、状态回传。
- 补齐底层硬件能力的代码实现：电机、LED、按键、惯导、气压计、电子罗盘、电池检测。
- 保留两类遥控链路的数据格式与交互节奏，确保后续应用端可以低成本接入。
- 文档迁移为章节化中文书籍结构，覆盖快速开始、硬件、固件、协议、测试、审阅与接手说明。
- 所有新增代码必须清晰分层，公共接口和复杂算法必须有中文注释。
- 静态验收通过后删除旧 Python 示例，旧固件保留归档用于对照。
- 第二阶段的应用端重构仅作为后续路线图说明，不纳入本次执行。

## Product Overview

第一阶段交付一个可配置、可编译、可审阅、可接手的嵌入式固件工程，以及一套完整中文文档。固件行为依据现有示例和硬件资料进行等价重建，验收以静态编译、主机单元测试、文档完整性和代码审阅为准，不进行真机验证。文档能够支撑后续人工接手、代码评审、后续真机阶段和第二阶段应用开发。

## Core Features

- 固件核心：飞行状态机、校准、起飞、降落、急停、姿态控制、失效保护。
- 硬件驱动代码：PWM 电机、状态 LED、功能按键、传感器、电池 ADC。
- 通信链路：无线局域网 UDP 控制链路与蓝牙 UART 控制链路。
- 协议契约：控制包、状态包、按键位、数据单位、周期与边界规则。
- 中文文档：迁移对照表、API 说明、协议规范、构建编译、静态测试、审阅清单、接手指南。
- 工程质量：统一构建脚本、主机单元测试、CI 校验、社区规范文件。
- 明确边界：本次不执行真机烧录、上电、飞行或硬件验收。

## Tech Stack Selection

- 固件：ESP-IDF 5.x，C11，ESP32-S3，FreeRTOS。
- 外设：I2C、SPI、LEDC PWM、ADC、GPIO。
- 通信：lwIP UDP、NimBLE GATT。
- 传感器：QMI8658A、SPA06-003、QMC5883P、电池电压 ADC。
- 测试：主机侧 C 单元测试；不接入真机硬件测试。
- 文档：mdBook，书籍根目录为 `docs/`，静态输出目录为 `docs/book/`。
- 构建：CMake、IDF 组件管理器、Shell 脚本、GitHub Actions。
- 后续阶段：Tauri v2、Vite、Vue 3、TypeScript、Element Plus、Tailwind CSS，仅作路线图，不在本次实施。

## Implementation Approach

采用“协议契约先行、组件分层实现、中文文档同步、静态验收后清理”的策略。先从现有 Python 示例中提取 API 行为、数据格式、通信周期和按键语义，形成 C 侧公共类型和协议编解码接口；再实现传感器、HAL、飞控核心和传输组件；最后用中文文档、主机单元测试和静态审阅固化成果。

关键决策：

- ESP-IDF 提供确定性实时控制、官方 ESP32-S3 驱动、分区和后续 OTA 扩展能力，优于继续依赖脚本运行时。
- C 侧不是逐行翻译，因为仓库中没有飞控算法源码；实现依据文档和示例行为进行等价重建。
- NimBLE GATT 用于 BLE UART，内存占用低于完整 Bluedroid，适合 ESP32-S3。
- WiFi AP 加 UDP 作为第一优先级链路，因为不依赖外部路由器，便于桌面、手机和嵌入式端互测。
- 组件边界按职责拆分：核心控制、传感器、板级 HAL、通信传输互不直接耦合，通过类型和回调交互。
- 真机验证移出本次范围：不烧录、不上电、不飞行；硬件行为通过代码审阅、静态检查和主机单元测试保证，后续单独安排真机阶段。
- 文档与代码同阶段完成，避免后续接手时出现“代码可见但语义不可读”的问题。

性能与可靠性：

- 控制环目标 1kHz，姿态融合目标 200Hz，遥测发送 20Hz，兼容现有 50ms 控制节奏。
- 协议编解码复杂度为 O(1)，状态包遍历为 O(9)，无动态内存分配热路径。
- 传感器任务、控制任务、通信任务通过 FreeRTOS 队列和事件组解耦。
- 控制任务中不执行阻塞式网络发送、BLE 通知或高频日志输出。
- 失联、低电量、校准未完成、传感器超时均进入明确状态机保护，禁止解锁电机。
- 以上性能指标作为设计目标和代码审阅依据，本次不通过真机测量验收。

## Implementation Notes

- 当前仓库没有 `drone.py`、C 源码、IDF 工程文件，所有 C 代码需从零实现。
- 本次不进行真机验证；所有硬件相关实现以原理图、数据手册和现有 Python 示例为依据。
- 引脚、I2C 地址、传感器校准参数、PWM 极性等无法真机确认的项，必须在 `docs/src/development/handoff.md` 中列为“待真机阶段确认”，不得伪装成已验证结论。
- 公共 API 统一使用 `drone_` 前缀，错误码统一使用 `esp_err_t`。
- 所有新增 `.c` 和 `.h` 文件顶部必须写中文文件级注释，说明职责、上下文、依赖和注意事项。
- 公共 API 必须写中文 Doxygen 注释，至少包含功能、参数、返回值和注意事项。
- 姿态融合、PID、混控、协议编解码必须有中文公式、单位、边界和限幅原因说明。
- 禁止无说明的魔法数字；协议常量、引脚、阈值、频率统一放入头文件宏或 Kconfig。
- 日志使用 ESP-IDF `ESP_LOGx`；开发阶段可输出诊断信息，发布阶段默认关闭高频调试日志。
- 不记录敏感信息；当前 WiFi AP 为开放网络，文档中必须明确安全边界。
- 旧 Python 代码先保留为对照，静态验收全部通过后再在独立提交中删除。
- 旧固件移动到 `firmware/legacy/`，并写明仅用于功能对照，不作为新构建产物。
- 阶段一不创建 Tauri 或 Vue 源码目录，只保留 `app/README.md` 和 `build/app/<os>` 占位说明。

## Architecture Design

```mermaid
flowchart TB
  Config["Kconfig and sdkconfig.defaults"] --> Main["main.c 初始化与任务创建"]
  Main --> Core["drone_core 状态机 控制环 协议"]
  Main --> Sensors["drone_sensors 传感器与电池"]
  Main --> Hal["drone_hal 电机 LED 按键"]
  Main --> Transport["drone_transport BLE 与 UDP"]
  Sensors --> Core
  Core --> Hal
  Core --> Transport
  Transport --> Core
  Core --> Docs["mdBook 中文协议与 API 文档"]
  Tests["主机单元测试与静态检查"] --> Core
  CI["GitHub Actions"] --> Main
  CI --> Docs
  Placeholder["阶段二 App 占位"] --> Transport
```

分层说明：

- `components/drone_core`：公共类型、协议编解码、状态机、姿态融合、PID、混控。
- `components/drone_sensors`：QMI8658A、SPA06-003、QMC5883P、电池 ADC。
- `components/drone_hal`：PWM 电机、状态 LED、功能按键。
- `components/drone_transport`：WiFi UDP 与 BLE UART 统一传输抽象。
- `main`：NVS 初始化、配置读取、外设初始化、FreeRTOS 任务创建和看门狗。
- `tests`：协议、PID、混控主机单元测试。
- `docs`：mdBook 中文书籍源文件和静态输出配置。

## Directory Structure

```text
drone/
├── CMakeLists.txt                         # [NEW] ESP-IDF 顶层工程入口，声明项目名、CMake 最低版本和组件目录。
├── sdkconfig.defaults                     # [NEW] ESP32-S3、16MB Flash、WiFi、BLE、日志等级默认配置。
├── partitions.csv                         # [NEW] 16MB Flash 分区布局，预留 NVS、PHY、应用和未来 OTA 空间。
├── idf_component.yml                      # [NEW] IDF 组件管理器依赖声明。
├── dependencies.lock                      # [NEW] 组件版本锁定文件，保证构建可复现。
├── main/
│   ├── CMakeLists.txt                     # [NEW] 主程序注册入口，声明依赖组件。
│   ├── Kconfig.projbuild                  # [NEW] 飞行模式、AP、UDP、BLE、控制频率等中文配置项。
│   └── main.c                             # [NEW] 初始化与任务创建；包含中文文件级注释。
├── components/
│   ├── README.md                          # [NEW] 组件分层说明、依赖关系和扩展约定。
│   ├── drone_core/
│   │   ├── CMakeLists.txt                 # [NEW] 核心组件构建脚本。
│   │   ├── README.md                      # [NEW] 核心组件职责、接口和中文维护说明。
│   │   ├── include/drone_types.h          # [NEW] 姿态、控制量、状态、飞行模式等公共类型。
│   │   ├── include/drone_protocol.h       # [NEW] 控制包和状态包编解码接口。
│   │   ├── include/drone_controller.h     # [NEW] 校准、起飞、降落、急停、控制和读状态 API。
│   │   ├── src/drone_protocol.c           # [NEW] 协议编解码、长度校验与边界处理。
│   │   ├── src/drone_controller.c         # [NEW] 状态机、校准门限、失效保护和动作执行。
│   │   ├── src/attitude.c                 # [NEW] 姿态融合实现，含中文公式与单位说明。
│   │   ├── src/pid.c                      # [NEW] 可配置 PID，含积分限幅和输出限幅说明。
│   │   └── src/mixer.c                    # [NEW] 四轴 X 型混控和急停输出。
│   ├── drone_sensors/
│   │   ├── CMakeLists.txt                 # [NEW] 传感器组件构建脚本。
│   │   ├── README.md                      # [NEW] 传感器组件接口与接线说明。
│   │   ├── include/qmi8658a.h             # [NEW] IMU 初始化和读取接口。
│   │   ├── include/spa06_003.h            # [NEW] 气压计初始化和读取接口。
│   │   ├── include/qmc5883p.h             # [NEW] 电子罗盘初始化和读取接口。
│   │   ├── include/battery_adc.h          # [NEW] 电池采集与低电量判断接口。
│   │   ├── src/qmi8658a.c                 # [NEW] QMI8658A 驱动。
│   │   ├── src/spa06_003.c                # [NEW] SPA06-003 驱动。
│   │   ├── src/qmc5883p.c                 # [NEW] QMC5883P 驱动。
│   │   └── src/battery_adc.c              # [NEW] ADC 采样、滤波和电压换算。
│   ├── drone_hal/
│   │   ├── CMakeLists.txt                 # [NEW] 板级外设组件构建脚本。
│   │   ├── README.md                      # [NEW] HAL 职责与引脚说明。
│   │   ├── include/motor_pwm.h            # [NEW] 四路 LEDC PWM 电机接口。
│   │   ├── include/status_led.h           # [NEW] 充电、电源、校准、联网 LED 接口。
│   │   ├── include/button.h               # [NEW] 功能按键消抖与事件接口。
│   │   ├── src/motor_pwm.c                # [NEW] PWM 初始化、占空比更新和急停保护。
│   │   ├── src/status_led.c               # [NEW] LED 状态机。
│   │   └── src/button.c                   # [NEW] 按键消抖和事件分发。
│   └── drone_transport/
│       ├── CMakeLists.txt                 # [NEW] 通信组件构建脚本。
│       ├── README.md                      # [NEW] 传输抽象、链路选择和安全边界说明。
│       ├── include/drone_transport.h      # [NEW] 统一传输抽象接口。
│       ├── include/wifi_udp.h             # [NEW] WiFi AP 与 UDP 接口。
│       ├── include/ble_uart.h             # [NEW] BLE UART 接口。
│       ├── src/drone_transport.c          # [NEW] 传输选择和回调分发。
│       ├── src/wifi_udp.c                 # [NEW] AP 启动、socket 绑定、非阻塞收发。
│       └── src/ble_uart.c                 # [NEW] NimBLE 服务注册、广播、写入回调和通知。
├── tests/
│   ├── CMakeLists.txt                     # [NEW] 主机侧测试入口。
│   ├── test_protocol.c                    # [NEW] 验证控制包和状态包编解码与异常长度。
│   ├── test_pid.c                         # [NEW] 验证 PID 输出边界和积分限幅。
│   └── test_mixer.c                       # [NEW] 验证四电机混控边界与急停输出。
├── docs/
│   ├── book.toml                          # [NEW] mdBook 配置，中文标题、作者和输出目录。
│   ├── .gitignore                         # [MODIFY] 从忽略 _build 改为忽略 book。
│   ├── theme/custom.css                   # [NEW] 代码块、提示框和表格样式。
│   ├── src/SUMMARY.md                     # [NEW] mdBook 中文章节目录。
│   ├── src/README.md                      # [NEW] 项目概览、新架构、阶段一范围、阶段二预告。
│   ├── src/quickstart.md                  # [NEW] 环境、编译和后续烧录说明；本次不执行烧录与飞行。
│   ├── src/hardware/overview.md           # [NEW] 硬件资源、引脚、传感器和电源说明。
│   ├── src/firmware/api.md                # [NEW] C API 与旧 Python API 对照。
│   ├── src/firmware/build.md              # [NEW] ESP-IDF 环境、配置、编译和日志。
│   ├── src/firmware/control.md            # [NEW] 校准、控制环、状态机和安全策略。
│   ├── src/protocols/control-packet.md    # [NEW] 8 字节控制包字段和按键位说明。
│   ├── src/protocols/state-packet.md      # [NEW] 18 字节状态包编码和单位说明。
│   ├── src/protocols/wifi-udp.md          # [NEW] WiFi AP 与 UDP 链路规范。
│   ├── src/protocols/ble-uart.md          # [NEW] BLE UART UUID、广播和通知规范。
│   ├── src/development/migration-map.md   # [NEW] Python 文件与函数到 C 组件和 API 的迁移对照。
│   ├── src/development/review-checklist.md # [NEW] 代码评审与静态检查清单；真机验收项留待后续阶段。
│   ├── src/development/handoff.md         # [NEW] 人工接手指南、调试方法、已知限制、待真机确认项与待办。
│   ├── src/development/decisions.md       # [NEW] 关键技术决策记录。
│   ├── src/development/testing.md         # [NEW] 主机测试和静态检查步骤，不含真机验证。
│   ├── src/app/usage.md                   # [NEW] 阶段二应用使用约定占位。
│   ├── src/app/build.md                   # [NEW] 阶段二构建与 build/app/<os> 约定占位。
│   ├── src/assets/                        # [NEW] 从 assets、hardware、docs/media 迁移必要图片。
│   ├── index.rst                          # [DELETE] Sphinx 入口，内容已迁移。
│   ├── conf.py                            # [DELETE] Sphinx 配置，已由 book.toml 替代。
│   ├── make.bat                           # [DELETE] Sphinx 构建脚本，已由脚本替代。
│   ├── README.md                          # [DELETE] Sphinx 说明，已迁移。
│   ├── about/about.rst                    # [DELETE] 内容迁移到项目概览。
│   ├── manual/quickref.rst                # [DELETE] 内容迁移到 API、控制和协议章节。
│   └── media/                             # [DELETE] 图片迁移到 src/assets 后删除。
├── firmware/
│   ├── legacy/README.md                   # [NEW] 旧固件归档说明和对照用途。
│   ├── legacy/01Studio-pyDrone-2022-06-22-1.bin # [MODIFY] 从 v1.0 目录移动到 legacy。
│   └── legacy/01Studio-pyDrone-2026-9-9-with-code-2022-6-31.bin # [MODIFY] 从 v1.1 目录移动到 legacy。
├── build/
│   ├── firmware/README.md                 # [NEW] 固件产物由脚本生成；本次仅本地编译验证，不提交二进制。
│   ├── app/README.md                      # [NEW] build/app/<os> 目录约定说明。
│   ├── app/windows/.gitkeep               # [NEW] Windows 产物目录占位。
│   ├── app/linux/.gitkeep                 # [NEW] Ubuntu 产物目录占位。
│   └── app/android/.gitkeep               # [NEW] Android 产物目录占位。
├── app/
│   └── README.md                          # [NEW] 说明旧 APK 保留现状与阶段二 Tauri 重构入口。
├── scripts/
│   ├── build-firmware.sh                  # [NEW] 封装 set-target、build、flash、monitor；本次只使用 build。
│   ├── build-docs.sh                      # [NEW] 封装 mdBook 构建与链接检查。
│   ├── run-host-tests.sh                  # [NEW] 配置并运行主机单元测试。
│   └── package-release.sh                 # [NEW] 汇总阶段一固件、文档、测试报告到发布目录。
├── .github/workflows/
│   ├── ci.yml                             # [NEW] 提交触发格式检查、主机测试和文档构建。
│   ├── build-firmware.yml                 # [NEW] ESP-IDF 工具链编译固件并上传产物，不做真机测试。
│   └── docs.yml                           # [NEW] 构建 mdBook 并上传静态文档产物。
├── examples/                              # [DELETE] 静态验收通过后删除全部旧 Python 示例。
├── assets/                                # [MODIFY] banner 图片保留，文档引用迁移到 docs/src/assets。
├── hardware/                              # [MODIFY] 原理图和图片保留，文档引用改为新路径。
├── .gitignore                             # [MODIFY] 增加 ESP-IDF、mdBook、测试产物规则并保留目录占位。
├── README.md                              # [MODIFY] 重写为中文工程说明、快速开始和目录结构。
├── README_zh.md                           # [MODIFY] 与 README.md 同步，说明阶段一和阶段二边界。
├── CHANGELOG.md                           # [MODIFY] 增加迁移版本、旧 Python 删除节点和阶段二入口。
├── CONTRIBUTING.md                        # [NEW] 分支、提交、中文注释、测试和 PR 规范。
├── CODE_OF_CONDUCT.md                     # [NEW] 社区行为准则。
├── SECURITY.md                            # [NEW] 漏洞反馈与安全飞行提示。
└── LICENSE                                # [MODIFY] 保留并补充第三方组件声明索引。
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

## 本次验收标准（不含真机）

- ESP-IDF 工程可配置、可编译、可生成固件产物；不烧录到真机。
- 主机单元测试全部通过，协议编解码覆盖异常长度和边界值。
- 中文文档覆盖迁移对照、API、协议、构建、静态测试、评审和接手。
- 公共 API 和复杂算法中文注释完整。
- 无法真机确认的硬件参数已在 `docs/src/development/handoff.md` 中明确列为待确认项。
- 未执行真机烧录、上电、飞行或硬件验收；相关步骤仅作为后续阶段文档。
- 旧 Python 代码在静态验收通过后删除。
- 阶段二应用未创建源码、未生成安装包，仅保留约定和占位。

## Todo 语义说明

现有 Todo 项保持不变；其中“执行阶段一验收”仅指上述静态验收，不包含真机验证。

## Agent Extensions

### SubAgent

- **code-explorer**
- Purpose: 在开始迁移前集中核对 Python 示例、Sphinx 文档、协议常量和待删除文件范围。
- Expected outcome: 输出准确的迁移目标清单和遗漏风险，避免误删或漏迁移。

### Skill

- **pdf**
- Purpose: 从硬件原理图 PDF 中提取引脚、连接和传感器接口信息，用于中文硬件文档和“待真机确认项”清单；不作为真机验证依据。
- Expected outcome: 形成可审阅的硬件连接说明，减少仅凭图片或猜测编写文档的风险。