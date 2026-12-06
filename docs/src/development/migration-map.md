# Python 到 C 迁移对照

## 文件级对照

| 旧文件 | 新位置/组件 | 说明 |
|---|---|---|
| `examples/Bluetooth_Control/pyDrone/main.py` | `main/main.c` + `components/drone_core/src/drone_controller.c` | 校准等待、控制解析、动作执行 |
| `examples/Bluetooth_Control/pyDrone/ble_simple_peripheral.py` | `components/drone_transport/src/ble_uart.c` | BLE GATT 外设、广播、通知 |
| `examples/Bluetooth_Control/pyDrone/ble_advertising.py` | `components/drone_transport/src/ble_uart.c` | 广播负载构造 |
| `examples/Bluetooth_Control/pyController/ble_simple_central.py` | 阶段二 App | BLE 扫描与连接属于应用端，阶段一不实现 |
| `examples/WiFi_Control/pyDrone/main.py` | `main/main.c` + `components/drone_transport/src/wifi_udp.c` | AP、UDP、控制与状态回传 |
| `examples/WiFi_Control/pyController/main.py` | 阶段二 App | WiFi 手柄属于应用端，阶段一不实现 |
| `docs/manual/quickref.rst` | `docs/src/firmware/api.md` 等 | API、协议、控制文档 |
| `docs/conf.py` / `docs/index.rst` / `docs/make.bat` | `docs/book.toml` / `docs/src/SUMMARY.md` | Sphinx 迁移为 mdBook |

## API 对照

| 旧 API | 新 C API |
|---|---|
| `drone.DRONE(flightmode=0)` | `drone_controller_create()` |
| `read_cal_data()` | `drone_controller_update_calibration()` |
| `read_calibrated()` | `drone_controller_update_calibration()` 的 `out_calibrated` |
| `take_off(distance=120)` | `drone_controller_take_off()` |
| `landing()` | `drone_controller_landing()` |
| `stop()` | `drone_controller_stop()` |
| `control(rol, pit, yaw, thr)` | `drone_controller_apply_control()` |
| `read_states()` | `drone_controller_read_states()` |

## 协议对照

| 旧行为 | 新实现 |
|---|---|
| 8 字节控制包 | `drone_protocol_decode_control()` |
| 18 字节状态包 | `drone_protocol_encode_state()` |
| `+32768` 偏移编码 | `DRONE_STATE_BIAS` |
| 50ms 发送周期 | `CONFIG_DRONE_TELEMETRY_PERIOD_MS` |
| UDP 端口 2390 | `CONFIG_DRONE_WIFI_UDP_PORT` |
| BLE UART UUID | `ble_uart.c` 中的 128 位 UUID 常量 |

## 明确未迁移到固件的内容

- BLE 扫描列表 UI、RSSI 图标、上/下/Start 选择逻辑：属于遥控器应用，阶段二实现；
- LCD 显示：阶段二 App 使用 Vue 界面替代；
- MicroPython REPL：ESP-IDF 工程不再提供。
