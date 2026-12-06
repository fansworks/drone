# 应用构建说明

## 前端构建

```bash
cd app
npm install
npm run build
```

产物位于 `app/dist/`，由 Tauri 打包时使用。

## Rust 测试

```bash
cd app/src-tauri
cargo test
```

协议模块使用 `desktop` feature 隔离，默认 `cargo test` 不需要安装 GTK/WebKit 桌面依赖。

## Windows

在 Windows 环境执行：

```powershell
./app/scripts/build-windows.ps1
```

产物复制到：

```text
build/app/windows/
```

## Ubuntu

需要安装 Tauri Linux 依赖：

```bash
sudo apt-get install -y libwebkit2gtk-4.1-dev libappindicator3-dev librsvg2-dev patchelf
```

然后执行：

```bash
./app/scripts/build-linux.sh
```

产物复制到：

```text
build/app/linux/
```

## Android

需要 Android SDK、Java 17 与 Android NDK。设置 `ANDROID_HOME` 后执行：

```bash
./app/scripts/build-android.sh
```

产物复制到：

```text
build/app/android/
```

## CI

仓库提供三个工作流：

- `.github/workflows/build-app-windows.yml`
- `.github/workflows/build-app-linux.yml`
- `.github/workflows/build-app-android.yml`

CI 只上传构建产物，不提交到 Git。
