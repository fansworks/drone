# pyDrone 工程文档

![pyDrone](assets/banner_zh.png)

pyDrone 是基于 ESP32-S3 的开源四轴飞行器。本仓库正在从资料型仓库迁移为规范工程仓库。

## 当前阶段

本次执行第一阶段：

- 将 MicroPython 示例迁移为 ESP-IDF C 工程；
- 将 Sphinx 文档迁移为 `docs/` 下的 mdBook 中文文档；
- 建立协议契约、单元测试与审阅清单；
- 静态验收通过后删除旧 Python 代码。

本次**不进行真机烧录、上电、飞行或硬件验收**。

## 后续阶段

第二阶段将基于 Tauri v2 重构遥控器应用：

- 前端：Vite + Vue 3 + TypeScript；
- 组件库：Element Plus 为主，Tailwind CSS 为辅；
- 平台：Windows、Ubuntu、Android；
- 产物：`build/app/<os>`。

第二阶段不在本次执行范围内。

## 仓库结构

```text
components/   飞控核心、传感器、HAL、传输组件
main/         ESP-IDF 入口与任务编排
tests/        主机侧 C 单元测试
docs/         mdBook 中文文档源
app/          阶段二遥控器应用入口与旧 APK 对照
firmware/     旧固件归档
build/        构建产物目录与占位
scripts/      构建、测试、文档脚本
```
