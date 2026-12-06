# 三端安装包流水线验证

## 状态

未完成。

## 背景

仓库已提供 Windows、Ubuntu、Android 构建脚本与 CI 工作流，并生成本地应用图标，但当前环境缺少部分平台工具链，未生成实际安装包。

## 目标

在真实 CI 环境或本地具备工具链时，完成三端可安装产物构建与冒烟验证。

## 范围

- Windows：MSI 安装包与 exe；
- Ubuntu：deb 与 AppImage；
- Android：APK；
- 版本号与命名；
- 产物复制到 `build/app/<os>`；
- CI artifacts 上传；
- 启动冒烟测试。

## 验收标准

- 三个平台至少各产出一份可安装包；
- 产物命名符合 `build/app/README.md` 约定；
- 安装包可在目标系统启动到连接页；
- APK 可安装到 Android 设备或模拟器，真机连接不在本任务范围；
- CI 日志无关键错误。

## 完成后迁移位置

完成并验收后删除本文件，在 `docs/src/app/release.md` 中记录发布流程、版本号规则、工具链要求与已知平台差异。
