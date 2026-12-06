//! Tauri 命令层。
//! 前端只调用这些命令，不直接访问 Rust 传输模块。

use tauri::{AppHandle, State};

use crate::error::AppError;
use crate::protocol::{encode_control_packet, BUTTON_LAND, BUTTON_RESERVED, BUTTON_STOP, BUTTON_TAKE_OFF};
use crate::state::{AppState, ControlState};
use crate::transport::{ble_status, MockDevice, UdpTransport};

/// 连接 UDP 飞控。
#[tauri::command]
pub fn connect_udp(
    app: AppHandle,
    state: State<'_, AppState>,
    host: String,
    port: u16,
) -> Result<String, AppError> {
    let mut transport = state.transport.lock().map_err(|e| AppError::State(e.to_string()))?;
    if transport.is_some() {
        return Err(AppError::AlreadyConnected);
    }

    *transport = Some(UdpTransport::connect(app, &host, port)?);
    Ok(format!("已连接 UDP {}:{}", host, port))
}

/// 断开当前链路。
#[tauri::command]
pub fn disconnect(state: State<'_, AppState>) -> Result<String, AppError> {
    let mut transport = state.transport.lock().map_err(|e| AppError::State(e.to_string()))?;
    if transport.take().is_none() {
        return Err(AppError::NotConnected);
    }
    Ok("已断开链路".to_string())
}

/// 发送当前摇杆控制量。
#[tauri::command]
pub fn send_control(
    state: State<'_, AppState>,
    roll: i16,
    pitch: i16,
    yaw: i16,
    thrust: i16,
) -> Result<String, AppError> {
    {
        let mut current = state.control.lock().map_err(|e| AppError::State(e.to_string()))?;
        *current = ControlState {
            roll,
            pitch,
            yaw,
            thrust,
        };
    }

    let packet = encode_control_packet(roll, pitch, yaw, thrust, 0);
    let transport = state.transport.lock().map_err(|e| AppError::State(e.to_string()))?;
    let transport = transport.as_ref().ok_or(AppError::NotConnected)?;
    transport.send_control(packet)?;
    Ok("控制包已发送".to_string())
}

/// 发送动作键。
#[tauri::command]
pub fn send_action(state: State<'_, AppState>, action: String) -> Result<String, AppError> {
    let button = match action.as_str() {
        "take_off" => BUTTON_TAKE_OFF,
        "land" => BUTTON_LAND,
        "reserved" => BUTTON_RESERVED,
        "stop" => BUTTON_STOP,
        _ => {
            return Err(AppError::InvalidArgument(format!("未知动作：{}", action)))
        }
    };

    let control = *state.control.lock().map_err(|e| AppError::State(e.to_string()))?;
    let packet = encode_control_packet(control.roll, control.pitch, control.yaw, control.thrust, button);
    let transport = state.transport.lock().map_err(|e| AppError::State(e.to_string()))?;
    let transport = transport.as_ref().ok_or(AppError::NotConnected)?;
    transport.send_control(packet)?;
    Ok(format!("动作 {} 已发送", action))
}

/// 启动本地 UDP 模拟设备。
#[tauri::command]
pub fn start_mock(state: State<'_, AppState>, port: u16) -> Result<String, AppError> {
    let mut mock = state.mock.lock().map_err(|e| AppError::State(e.to_string()))?;
    if mock.is_some() {
        return Err(AppError::AlreadyConnected);
    }
    *mock = Some(MockDevice::start(port)?);
    Ok(format!("模拟设备已启动，端口 {}", port))
}

/// 停止本地 UDP 模拟设备。
#[tauri::command]
pub fn stop_mock(state: State<'_, AppState>) -> Result<String, AppError> {
    let mut mock = state.mock.lock().map_err(|e| AppError::State(e.to_string()))?;
    if mock.take().is_none() {
        return Err(AppError::NotConnected);
    }
    Ok("模拟设备已停止".to_string())
}

/// 查询 BLE 能力状态。
#[tauri::command]
pub fn get_ble_status() -> Result<String, AppError> {
    ble_status()
}
