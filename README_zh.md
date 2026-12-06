# pyDrone 工程仓库（中文）

![pyDrone](assets/banner_zh.png)

本文件与 `README.md` 保持同步，提供中文工程说明。

## 项目状态

- 第一阶段已完成代码、协议与中文文档迁移；
- 第二阶段已完成 Tauri 跨平台遥控器；
- 当前验证范围：静态编译、单元测试、前端构建、文档构建；
- 当前不验证范围：真机烧录、上电、飞行、硬件参数标定、真实 BLE 设备连接。

## 常用命令

```bash
./scripts/run-host-tests.sh
./scripts/build-firmware.sh build
./scripts/build-docs.sh

cd app && npm install && npm run dev
cd app && npm run test:unit && npm run build
cd app/src-tauri && cargo test
```

## 遥控器功能

- 连接管理：UDP、模拟设备、BLE 状态查询；
- 控制页：虚拟摇杆、起飞、降落、急停；
- 仪表盘：姿态、高度、电池、控制量与曲线；
- 日志页：连接、命令和错误事件；
- 设置页：本地偏好与告警阈值。

## 构建产物

```bash
./app/scripts/build-linux.sh
./app/scripts/build-android.sh
powershell -File app/scripts/build-windows.ps1
```

产物位于 `build/app/windows`、`build/app/linux`、`build/app/android`，不提交 Git。

## 文档入口

- `docs/src/README.md`
- `docs/src/quickstart.md`
- `docs/src/app/usage.md`
- `docs/src/app/build.md`
- `docs/src/development/handoff.md`

## 安全提示

未完成真机验证前，请不要实际飞行。
