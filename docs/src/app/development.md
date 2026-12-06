# 应用开发说明

## 架构

```text
Vue 页面 / 组件
    ↓
Pinia 状态仓库
    ↓
src/api/tauri.ts
    ↓
Tauri Commands（Rust）
    ↓
协议编解码 + UDP/BLE/Mock 传输
```

前端不直接访问串口或网络，所有平台能力通过 Tauri commands 调用。

## 关键目录

| 路径 | 职责 |
|---|---|
| `app/src/views` | 页面 |
| `app/src/components` | 可复用组件 |
| `app/src/stores` | Pinia 状态 |
| `app/src/composables` | 控制循环与遥测订阅 |
| `app/src/api/tauri.ts` | Tauri 命令封装 |
| `app/src-tauri/src/protocol.rs` | 协议镜像 |
| `app/src-tauri/src/commands.rs` | 前端命令 |
| `app/src-tauri/src/transport` | UDP、BLE、Mock 传输 |

## 添加新页面

1. 在 `app/src/views/` 新建 `.vue` 文件；
2. 在 `app/src/router/index.ts` 注册路由；
3. 在 `App.vue` 的 `navItems` 添加导航项；
4. 如涉及遥测，调用 `useTelemetry()`；
5. 如涉及命令，调用 `useFlightCommands()`。

## 添加新命令

1. 在 `app/src-tauri/src/commands.rs` 添加 `#[tauri::command]` 函数；
2. 在 `app/src-tauri/src/lib.rs` 的 `generate_handler!` 注册；
3. 在 `app/src/api/tauri.ts` 的 `commands` 中添加前端封装；
4. 在中文文档中说明命令用途。

## 测试

```bash
cd app
npm run test:unit
npm run build
cd src-tauri && cargo test
```

浏览器预览模式下 Tauri 命令不可用，界面会显示默认遥测值并记录错误日志。
