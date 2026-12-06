#![allow(dead_code)]

//! pyDrone 遥控器 Tauri 库入口。
//! 默认构建只编译协议与错误类型，便于在无桌面系统依赖的环境运行单元测试；
//! 启用 desktop feature 后注册 Tauri 命令并启动应用。

mod error;
mod protocol;

#[cfg(feature = "desktop")]
mod commands;
#[cfg(feature = "desktop")]
mod state;
#[cfg(feature = "desktop")]
mod transport;

#[cfg(feature = "desktop")]
use commands::{
    connect_udp, disconnect, get_ble_status, send_action, send_control, start_mock, stop_mock,
};
#[cfg(feature = "desktop")]
use state::AppState;

/// 启动 Tauri 应用。
#[cfg(feature = "desktop")]
pub fn run() {
    tauri::Builder::default()
        .manage(AppState::default())
        .invoke_handler(tauri::generate_handler![
            connect_udp,
            disconnect,
            send_control,
            send_action,
            start_mock,
            stop_mock,
            get_ble_status
        ])
        .run(tauri::generate_context!())
        .expect("pyDrone 遥控器启动失败");
}

/// 非桌面 feature 下的占位入口，仅用于测试构建。
#[cfg(not(feature = "desktop"))]
pub fn run() {
    eprintln!("当前构建未启用 desktop feature，无法启动 Tauri 应用");
}
