//! BLE 平台适配接口。
//! 当前静态迁移版本不连接真实设备，仅提供能力状态查询。
//! 后续可在此模块接入桌面 BLE 库或 Android 插件。

use crate::error::AppError;

/// 查询当前构建的 BLE 支持状态。
pub fn ble_status() -> Result<String, AppError> {
    Ok("当前构建未启用真实 BLE 链路，请使用 UDP 或模拟模式".to_string())
}
