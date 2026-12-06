# 控制环与安全策略

## 任务分工

| 任务 | 周期 | 职责 |
|---|---|---|
| 控制任务 | `CONFIG_DRONE_CONTROL_HZ`，默认 1kHz | 读传感器、姿态融合、状态机、混控、PWM |
| 遥测任务 | `CONFIG_DRONE_TELEMETRY_PERIOD_MS`，默认 50ms | 读取状态并通过 WiFi/BLE 回传 |
| 通信任务 | 事件驱动 | 接收控制包并投递到控制队列 |

控制任务不执行阻塞式网络发送或 BLE 通知，避免通信慢客户端拖垮控制环。

## 飞行状态机

```mermaid
stateDiagram-v2
    [*] --> CALIBRATING
    CALIBRATING --> READY: 校准通过
    READY --> FLYING: 起飞
    FLYING --> LANDING: 降落
    LANDING --> READY: 落地后人工确认
    FLYING --> EMERGENCY_STOP: X键
    LANDING --> EMERGENCY_STOP: X键
    READY --> EMERGENCY_STOP: X键
    CALIBRATING --> FAULT: 传感器故障
    FLYING --> FAULT: 传感器故障
    EMERGENCY_STOP --> FLYING: 重新起飞
    FAULT --> READY: 故障消除且校准通过
```

## 安全规则

- 校准未通过时禁止电机输出；
- 传感器故障时进入 `FAULT` 并锁死电机；
- 急停后忽略摇杆输入，只能重新起飞恢复；
- 只有 `FLYING` 与 `LANDING` 状态才给基础油门；
- 降落过程中允许姿态控制，便于修正落点；
- 失联保护与低电量保护的状态入口已预留，真机阶段需完成阈值标定。

## 姿态与控制

- 姿态融合：加速度计低频 + 陀螺仪高频互补滤波；
- PID：积分限幅与输出限幅，防止积分饱和；
- 混控：四轴 X 型，符号方向为静态默认值；
- 所有公式、单位与限幅原因均在源码中文注释中说明。

> 本阶段没有真机验证，上述控制参数仅作为静态迁移基线。
