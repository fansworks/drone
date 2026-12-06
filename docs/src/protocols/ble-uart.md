# BLE UART 链路

## Nordic UART Service

| 角色 | UUID |
|---|---|
| Service | `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` |
| RX / Write | `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` |
| TX / Notify | `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` |

特征属性：

- TX：READ | NOTIFY；
- RX：WRITE | WRITE_NO_RESPONSE。

## 广播

- 广播名：`pyDrone`；
- 广播中包含 UART Service UUID；
- 手柄端按广播名和 Service UUID 过滤设备。

## 数据流

1. 飞控作为 BLE 外设广播；
2. 手柄扫描并连接；
3. 手柄发现 RX/TX 特征；
4. 手柄每 50ms 写 8 字节控制包；
5. 飞控收到后回传 18 字节状态通知。

## 实现说明

固件端使用 NimBLE GATT 实现，比完整 Bluedroid 占用更少内存。当前未启用绑定与加密，仅限开发调试。
