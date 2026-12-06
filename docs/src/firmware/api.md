# 固件 API

所有公共 API 使用 `drone_` 前缀，错误码使用 `esp_err_t`。

## 公共类型

| 类型 | 说明 |
|---|---|
| `drone_flight_mode_t` | 飞行模式：`0` 无头，`1` 有头 |
| `drone_flight_state_t` | 飞行状态机状态 |
| `drone_vector3_t` | 三轴整数向量 |
| `drone_control_t` | 解码后的控制量，不是 8 字节线上包布局 |
| `drone_state_t` | 状态快照，对应 18 字节状态包 |

## 协议接口

| C API | 旧 Python 行为 | 说明 |
|---|---|---|
| `drone_protocol_decode_control()` | 飞控端解析手柄 8 字节数据 | 把摇杆原始值映射为 `[-100, 100]` |
| `drone_protocol_encode_state()` | 飞控端回传 18 字节状态 | 使用 `+32768` 偏移编码 |
| `drone_protocol_decode_state()` | 手柄端解码状态 | 供后续 App 与测试使用 |

## 飞控接口

| C API | 旧 Python API | 说明 |
|---|---|---|
| `drone_controller_create()` | `drone.DRONE(flightmode=0)` | 创建控制器，指定飞行模式 |
| `drone_controller_destroy()` | 对象析构 | 释放控制器 |
| `drone_controller_update_calibration()` | `read_cal_data()` / `read_calibrated()` | 更新融合校准值并判断门限 |
| `drone_controller_apply_control()` | `control(rol, pit, yaw, thr)` | 应用摇杆控制量 |
| `drone_controller_handle_buttons()` | 旧示例中的 `text[5]` 按键判断 | 处理起飞/降落/急停/预留键 |
| `drone_controller_take_off()` | `take_off(distance=120)` | 起飞到指定高度 |
| `drone_controller_landing()` | `landing()` | 降落，允许控制 |
| `drone_controller_stop()` | `stop()` | 急停 |
| `drone_controller_read_states()` | `read_states()` | 生成 9 项状态快照 |
| `drone_controller_get_control()` | 内部状态 | 供混控器读取当前控制量 |
| `drone_controller_set_sensor_fault()` | 无对应旧 API | 传感器故障时锁死电机 |

## 组件接口

| 组件 | 主要接口 |
|---|---|
| `drone_sensors` | `drone_sensor_bus_init()`、`qmi8658a_read()`、`spa06_003_read()`、`qmc5883p_read()`、`battery_adc_read_mv_div10()` |
| `drone_hal` | `motor_pwm_set_all()`、`motor_pwm_stop()`、`status_led_set()`、`status_led_blink()`、`button_read()` |
| `drone_transport` | `drone_transport_init()`、`drone_transport_send_state()` |

## 命名统一

旧文档中存在的命名差异已统一：

- `takeoff` / `take_off` → `drone_controller_take_off()`；
- `DRONE` / `Drone` → `drone_` 前缀 C API；
- 文档基线统一为 v1.1。
