# pyDrone 工程仓库（中文）

![pyDrone](assets/banner_zh.png)

本文件与 `README.md` 保持同步，提供中文工程说明。

## 项目状态

- 第一阶段：已完成代码与中文文档迁移；
- 第二阶段：Tauri 遥控器应用尚未实现；
- 当前验证范围：静态编译、主机单元测试、文档构建、代码审阅；
- 当前不验证范围：真机烧录、上电、飞行、硬件参数标定。

## 常用命令

```bash
./scripts/run-host-tests.sh
./scripts/build-firmware.sh build
./scripts/build-docs.sh
```

## 硬件资源

| 类别 | 资源 |
|---|---|
| 主控 | ESP32-S3-WROOM-1（N16R8），WiFi/BLE |
| 电机 | 4 x 716 空心杯电机 |
| 传感器 | QMI8658A、SPA06-003、QMC5883P |
| LED | 充电、电源、校准、联网 |
| 电池 | 400mAh 3.7V 锂电池，板载充电 |

## 文档入口

- `docs/src/README.md`
- `docs/src/quickstart.md`
- `docs/src/development/handoff.md`
- `docs/src/development/review-checklist.md`

## 安全提示

未完成真机验证前，请不要实际飞行。
