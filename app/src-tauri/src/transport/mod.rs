//! 传输层模块。
//! UDP 是全平台基线；BLE 提供平台适配接口；Mock 用于无真机验证。

pub mod ble;
pub mod mock;
pub mod udp;

pub use ble::ble_status;
pub use mock::MockDevice;
pub use udp::UdpTransport;
