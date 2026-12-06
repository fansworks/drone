# 应用产物目录约定

阶段二实现 Tauri 遥控器后，可安装程序按操作系统放入以下目录：

```text
build/app/windows/   # exe、msi
build/app/linux/     # deb、AppImage
build/app/android/   # apk
```

阶段一只创建占位目录和本说明，不生成任何安装包。

## 命名约定

建议产物命名包含项目名、版本与目标平台，例如：

- `pydrone-controller-0.2.0-windows-x64.msi`
- `pydrone-controller-0.2.0-linux-x64.deb`
- `pydrone-controller-0.2.0-android.apk`
