# 构建与烧录说明

## 静态编译

阶段一仅验证工程可编译：

```bash
./scripts/build-firmware.sh build
```

脚本会执行：

```bash
idf.py set-target esp32s3
idf.py build
```

固件产物默认位于 ESP-IDF 的 `build/` 目录。发布打包脚本会汇总到 `build/release/`。

## 配置

工程配置入口：

- `sdkconfig.defaults`：默认目标芯片、Flash、分区表、WiFi、BLE、日志等级；
- `main/Kconfig.projbuild`：飞行模式、控制频率、AP 名称、UDP 端口、BLE 名称、引脚与阈值；
- `partitions.csv`：16MB Flash 分区布局，预留 OTA 空间。

修改配置后执行：

```bash
idf.py menuconfig
idf.py build
```

## 主机测试

```bash
./scripts/run-host-tests.sh
```

主机测试不依赖 ESP-IDF，也不访问硬件。

## 烧录（本次不执行）

以下命令仅作为后续真机阶段说明，本次不执行：

```bash
idf.py -p PORT flash monitor
```

真机阶段必须先确认：

1. 引脚与原理图一致；
2. 电机方向与混控符号正确；
3. 传感器地址与量程正确；
4. 失联保护与急停可用；
5. 低电量阈值合理。
