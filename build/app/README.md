# 应用产物目录

阶段二 Tauri 遥控器按目标系统输出可安装程序：

```text
build/app/windows/   # exe、msi
build/app/linux/     # deb、AppImage
build/app/android/   # apk
```

## 构建入口

```bash
./app/scripts/build-windows.ps1   # Windows PowerShell
./app/scripts/build-linux.sh      # Ubuntu
./app/scripts/build-android.sh    # Android
```

## 产物规则

- 产物目录仅保留 `.gitkeep` 与本说明，实际安装包不提交 Git；
- 命名建议包含项目名、版本与目标平台，例如：
  - `pydrone-controller-0.2.0-windows-x64.msi`
  - `pydrone-controller-0.2.0-linux-x64.deb`
  - `pydrone-controller-0.2.0-android.apk`
- CI 构建后通过 artifacts 上传，不在仓库提交二进制。

## 当前状态

当前仓库已实现 Tauri 工程与三端构建脚本。是否生成本地安装包取决于当前机器是否具备对应平台工具链。
