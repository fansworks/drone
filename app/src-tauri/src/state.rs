//! Tauri 应用共享状态。

use std::sync::Mutex;

use crate::transport::{MockDevice, UdpTransport};

/// 当前摇杆与油门控制量。
#[derive(Debug, Clone, Copy)]
pub struct ControlState {
    pub roll: i16,
    pub pitch: i16,
    pub yaw: i16,
    pub thrust: i16,
}

impl Default for ControlState {
    fn default() -> Self {
        Self {
            roll: 0,
            pitch: 0,
            yaw: 0,
            thrust: 0,
        }
    }
}

/// 应用状态。
#[derive(Default)]
pub struct AppState {
    pub transport: Mutex<Option<UdpTransport>>,
    pub mock: Mutex<Option<MockDevice>>,
    pub control: Mutex<ControlState>,
}
