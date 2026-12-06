# pyDrone 工程仓库

![pyDrone](assets/banner_zh.png)

pyDrone 是基于 ESP32-S3 的开源四轴飞行器。本仓库已从资料型仓库迁移为工程型仓库，包含 ESP-IDF C 固件、mdBook 中文文档和 Tauri 跨平台遥控器。

## 项目状态

- 第一阶段已完成：ESP-IDF C 固件骨架、四个 C 组件、主机单元测试、mdBook 中文文档、旧 Python 清理；
- 第二阶段已完成：Tauri v2 遥控器、Vue 3 + Element Plus 界面、UDP/Mock 链路、Rust 协议镜像、三端构建脚本与 CI；
- 当前验证范围：静态编译、主机/前端/Rust 单元测试、前端构建、文档构建；
- 当前不验证范围：真机烧录、上电、飞行、硬件参数标定、真实 BLE 设备连接。

## 快速开始

```bash
# C 主机测试
./scripts/run-host-tests.sh

# ESP-IDF 静态编译（需要 IDF 5.x）
./scripts/build-firmware.sh build

# 构建中文文档
./scripts/build-docs.sh

# 前端开发
cd app && npm install && npm run dev

# 前端测试与构建
cd app && npm run test:unit && npm run build

# Rust 协议测试
cd app/src-tauri && cargo test
```

## 遥控器应用

应用位于 `app/`，基于：

- Tauri v2；
- Vite 5 + Vue 3 + TypeScript；
- Element Plus 为主组件库；
- Tailwind CSS 为辅助样式层；
- Pinia + Vue Router。

无真机验证时可使用模拟设备：

```bash
cd app
npm run mock
```

三端构建脚本：

```bash
./app/scripts/build-linux.sh
./app/scripts/build-android.sh
powershell -File app/scripts/build-windows.ps1
```

产物输出到 `build/app/<os>`，不提交 Git。

## 目录结构

```text
components/   飞控核心、传感器、HAL、传输组件
main/         ESP-IDF 入口与任务编排
tests/        主机侧 C 单元测试
docs/         mdBook 中文文档源
app/          Tauri 遥控器应用
firmware/     旧固件归档
build/        固件、文档、应用产物目录
scripts/      固件与文档脚本
.github/      CI 工作流
```

## 文档

完整文档见 `docs/`，本地构建后输出至 `docs/book/`。

- [项目概览](docs/src/README.md)
- [快速开始](docs/src/quickstart.md)
- [应用使用说明](docs/src/app/usage.md)
- [应用构建说明](docs/src/app/build.md)
- [人工接手指南](docs/src/development/handoff.md)

## 安全提示

当前固件与应用未完成真机验证，不得直接用于实际飞行。所有硬件参数均需在真机阶段按原理图与实测数据确认。
