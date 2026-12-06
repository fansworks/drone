# 协议对接说明

应用端不直接编译固件 C 组件，而是以 `docs/src/protocols/` 为契约，在 Rust 侧实现协议镜像。

## 控制包

控制包固定 8 字节：

- `byte[1..4]`：摇杆值；
- `byte[5]`：动作键；
- `byte[0]`、`byte[6]`、`byte[7]`：保留写 0。

摇杆编码：

```text
value == 0   -> 127
value > 0    -> 155 + value
value < 0    -> 100 + value
```

## 状态包

状态包固定 18 字节，由 9 个 16 位字段组成。每个字段使用 `value + 32768` 偏移编码，高字节在前。

前端显示换算：

| 字段 | 换算 |
|---|---|
| Roll / Pitch / Yaw | `raw / 100` 度 |
| 遥控器 Roll / Pitch | `raw / 10` |
| 遥控器 Yaw | `raw / 200` |
| 遥控器推力 | `raw * 2 - 100` |
| 电池 | `raw / 100` V |
| 高度 | `raw / 100` m |

## Rust 测试

`app/src-tauri/src/protocol.rs` 包含：

- 控制包中位与边界编码测试；
- 状态包字段解码测试；
- 异常长度测试。

执行：

```bash
cd app/src-tauri
cargo test
```

## 契约同步

修改协议时必须同时更新：

1. `components/drone_core/include/drone_types.h`
2. `components/drone_core/src/drone_protocol.c`
3. `app/src-tauri/src/protocol.rs`
4. `docs/src/protocols/*.md`
5. 两端单元测试
