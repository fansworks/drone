# pyDrone Controller

基于 Tauri v2 的跨平台遥控器应用，前端使用 Vite 5 + Vue 3 + TypeScript + Element Plus + Tailwind CSS。

## 开发命令

```bash
npm install
npm run dev
npm run build
npm run test:unit
cd src-tauri && cargo test
```

运行 Tauri 桌面应用（需要系统 WebView 依赖）：

```bash
npm run tauri:dev
```

## 目录结构

```text
src/             Vue 页面、组件、状态仓库与组合式函数
src-tauri/       Rust 命令、协议镜像、UDP/BLE/Mock 传输与打包配置
scripts/         三端构建脚本与本地 UDP 模拟飞控
public/          静态资源
dist/            前端构建产物，不提交
```

## 本地无真机验证

```bash
npm run mock
```

该命令启动本地 UDP 模拟飞控，监听 `127.0.0.1:2390`，返回测试状态包。应用中点击“启动模拟设备”后连接 `127.0.0.1:2390` 即可验证完整链路。

## 平台产物

```bash
./scripts/build-windows.ps1
./scripts/build-linux.sh
./scripts/build-android.sh
```

产物输出到 `build/app/<os>`，不提交到 Git。
