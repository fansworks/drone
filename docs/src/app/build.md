# 应用构建约定（阶段二占位）

阶段二实现 Tauri 应用后，可安装程序按目标系统放入：

```text
build/app/windows/   # exe、msi
build/app/linux/     # deb、AppImage
build/app/android/   # apk
```

## 建议构建命令（阶段二实现）

```bash
# Windows
powershell -File app/scripts/build-windows.ps1

# Ubuntu
./app/scripts/build-linux.sh

# Android
./app/scripts/build-android.sh
```

## 当前状态

- 阶段一不创建 `app/src-tauri/` 与 `app/src/`；
- 阶段一不生成任何安装包；
- `build/app/<os>/.gitkeep` 仅用于保留目录结构；
- 旧 APK `app/pyController_V1.1.0.apk` 保留用于功能对照。
