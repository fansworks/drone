# 真实 BLE 平台适配

## 状态

未完成。

## 背景

当前 App 已具备 BLE 状态查询入口，但 Rust 侧 `ble.rs` 只提供能力说明，不连接真实设备。固件端已实现 NimBLE UART 服务。

## 目标

让遥控器在 Windows、Ubuntu 与 Android 上通过 BLE UART 连接 `pyDrone`，并保持旧 Nordic UART UUID 兼容。

## 方案草案

- Windows / Ubuntu：评估 `btleplug` 或稳定维护的 Rust BLE 库；
- Android：通过 Tauri Android 插件或 JNI 调用系统 BLE API；
- 保持统一 `Transport` 抽象，不让平台差异进入 UI；
- BLE 失败时自动提示并允许继续使用 UDP。

## 验收标准

- 可扫描到广播名 `pyDrone` 的设备；
- 可发现 UART Service 与 RX/TX 特征；
- 可按 50ms 周期写入 8 字节控制包；
- 可接收 18 字节状态通知；
- 三端至少完成编译级验证；
- 真机连接测试留到真机验证阶段。

## 完成后迁移位置

完成并验收后删除本文件，在 `docs/src/app/ble.md` 中记录平台依赖、权限配置、扫描流程、连接流程与故障排查。
