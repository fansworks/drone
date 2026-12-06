# 快速开始

> 当前阶段只提供静态编译与主机测试流程，不包含真机烧录、上电与飞行验证。

## 1. 准备环境

- ESP-IDF 5.x（建议 5.1 或更高版本）；
- CMake 3.16 或更高版本；
- Python 3（ESP-IDF 工具链依赖）；
- 可选：mdBook，用于本地构建文档。

## 2. 运行主机单元测试

```bash
./scripts/run-host-tests.sh
```

测试覆盖：

- 8 字节控制包与 18 字节状态包编解码；
- PID 输出与积分限幅；
- 四轴混控边界。

## 3. 静态编译固件

```bash
./scripts/build-firmware.sh build
```

该脚本执行：

```bash
idf.py set-target esp32s3
idf.py build
```

不会执行 `flash` 或 `monitor`。

## 4. 构建文档

```bash
./scripts/build-docs.sh
```

文档输出目录为 `docs/book/`。

## 5. 安全提示

当前固件未完成真机验证，不得直接用于实际飞行。详见 [人工接手指南](development/handoff.md)。
