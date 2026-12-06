# pyDrone 工程仓库

![pyDrone](assets/banner_zh.png)

pyDrone 是基于 ESP32-S3 的开源四轴飞行器。本仓库已从资料型仓库迁移为工程型仓库，采用 ESP-IDF C 固件与 mdBook 中文文档。

## 当前阶段

第一阶段已完成：

- ESP-IDF C 工程骨架；
- 飞控核心、传感器、HAL、通信传输组件；
- 8 字节控制包与 18 字节状态包协议；
- 主机单元测试；
- `docs/` 下的 mdBook 中文文档；
- 旧 Python 示例移除，旧固件归档。

本次仅做静态迁移与验证，**不进行真机烧录、上电、飞行或硬件验收**。

第二阶段将基于 Tauri v2 实现跨平台遥控器应用，支持 Windows、Ubuntu、Android，产物放入 `build/app/<os>`。

## 快速开始

```bash
# 主机单元测试（不需要 ESP-IDF 与真机）
./scripts/run-host-tests.sh

# ESP-IDF 静态编译
./scripts/build-firmware.sh build

# 构建中文文档
./scripts/build-docs.sh
```

## 目录结构

```text
components/   飞控核心、传感器、HAL、传输组件
main/         ESP-IDF 入口与任务编排
tests/        主机侧 C 单元测试
docs/         mdBook 中文文档源
app/          阶段二遥控器入口与旧 APK 对照
firmware/     旧固件归档
build/        固件、文档、应用产物目录
scripts/      构建、测试、文档脚本
.github/      CI 工作流
```

## 文档

完整文档见 `docs/`，本地构建后输出至 `docs/book/`。

推荐入口：

- [项目概览](docs/src/README.md)
- [快速开始](docs/src/quickstart.md)
- [人工接手指南](docs/src/development/handoff.md)
- [评审清单](docs/src/development/review-checklist.md)

## 安全提示

当前固件未完成真机验证，不得直接用于实际飞行。所有硬件参数均需在真机阶段按原理图与实测数据确认。
