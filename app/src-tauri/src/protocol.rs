//! Rust 侧协议镜像。
//! 契约来自 docs/src/protocols/，与固件 C 实现保持一致。
//! 控制包 8 字节，状态包 18 字节，状态值使用 +32768 偏移编码。

use serde::Serialize;

use crate::error::AppError;

pub const CONTROL_PACKET_SIZE: usize = 8;
pub const STATE_PACKET_SIZE: usize = 18;
pub const STATE_BIAS: i32 = 32768;
pub const STICK_NEUTRAL_MIN: i16 = 100;
pub const STICK_NEUTRAL_MAX: i16 = 155;

pub const BUTTON_TAKE_OFF: u8 = 0x18;
pub const BUTTON_LAND: u8 = 0x48;
pub const BUTTON_RESERVED: u8 = 0x28;
pub const BUTTON_STOP: u8 = 0x88;

/// 前端展示用遥测快照。
/// 字段名使用前端约定的小驼峰，Rust 侧通过 allow 保持协议一致。
#[allow(non_snake_case)]
#[derive(Debug, Clone, Serialize, PartialEq)]
pub struct TelemetrySnapshot {
    pub rollDeg: f64,
    pub pitchDeg: f64,
    pub yawDeg: f64,
    pub controlRoll: f64,
    pub controlPitch: f64,
    pub controlYaw: f64,
    pub controlThrust: f64,
    pub batteryVolt: f64,
    pub altitudeMeter: f64,
    pub linked: bool,
}

/// 把 [-100, 100] 控制量编码为旧协议摇杆字节。
fn encode_stick(value: i16) -> u8 {
    let clamped = value.clamp(-100, 100);
    if clamped == 0 {
        127
    } else if clamped > 0 {
        (STICK_NEUTRAL_MAX + clamped) as u8
    } else {
        (STICK_NEUTRAL_MIN + clamped) as u8
    }
}

/// 生成一个 8 字节控制包。
/// byte[0]、byte[6]、byte[7] 旧协议未定义，这里写 0。
pub fn encode_control_packet(roll: i16, pitch: i16, yaw: i16, thrust: i16, buttons: u8) -> [u8; CONTROL_PACKET_SIZE] {
    let mut packet = [0u8; CONTROL_PACKET_SIZE];
    packet[1] = encode_stick(roll);
    packet[2] = encode_stick(pitch);
    packet[3] = encode_stick(yaw);
    packet[4] = encode_stick(thrust);
    packet[5] = buttons;
    packet
}

/// 读取一个偏移编码的 16 位状态值。
fn decode_biased(high: u8, low: u8) -> i16 {
    let biased = ((high as i32) << 8) | low as i32;
    (biased - STATE_BIAS) as i16
}

/// 写入一个偏移编码的 16 位状态值。
fn encode_biased(value: i16) -> [u8; 2] {
    let biased = (value as i32 + STATE_BIAS) as u16;
    [(biased >> 8) as u8, (biased & 0xff) as u8]
}

/// 把 18 字节状态包解析为前端遥测快照。
pub fn decode_state_packet(packet: &[u8]) -> Result<TelemetrySnapshot, AppError> {
    if packet.len() < STATE_PACKET_SIZE {
        return Err(AppError::InvalidArgument("状态包长度不足 18 字节".into()));
    }

    let values: Vec<i16> = (0..9)
        .map(|i| decode_biased(packet[i * 2], packet[i * 2 + 1]))
        .collect();

    Ok(TelemetrySnapshot {
        rollDeg: values[0] as f64 / 100.0,
        pitchDeg: values[1] as f64 / 100.0,
        yawDeg: values[2] as f64 / 100.0,
        controlRoll: values[3] as f64 / 10.0,
        controlPitch: values[4] as f64 / 10.0,
        controlYaw: values[5] as f64 / 200.0,
        controlThrust: values[6] as f64 * 2.0 - 100.0,
        batteryVolt: values[7] as f64 / 100.0,
        altitudeMeter: values[8] as f64 / 100.0,
        linked: true,
    })
}

/// 构造本地模拟状态包，用于无真机验证。
pub fn build_mock_state_packet(tick: u64) -> [u8; STATE_PACKET_SIZE] {
    let raw = [
        (tick % 1800) as i16 - 900,
        ((tick / 2) % 900) as i16 - 450,
        (tick % 3600) as i16 - 1800,
        0,
        0,
        0,
        50,
        380,
        (tick % 120) as i16,
    ];

    let mut packet = [0u8; STATE_PACKET_SIZE];
    for (index, value) in raw.iter().enumerate() {
        let bytes = encode_biased(*value);
        packet[index * 2] = bytes[0];
        packet[index * 2 + 1] = bytes[1];
    }
    packet
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn control_packet_maps_neutral_and_limits() {
        let packet = encode_control_packet(0, -100, 100, 50, BUTTON_TAKE_OFF);
        assert_eq!(packet.len(), CONTROL_PACKET_SIZE);
        assert_eq!(packet[1], 127);
        assert_eq!(packet[2], 0);
        assert_eq!(packet[3], 255);
        assert_eq!(packet[4], 205);
        assert_eq!(packet[5], BUTTON_TAKE_OFF);
    }

    #[test]
    fn state_packet_roundtrip_fields() {
        let packet = build_mock_state_packet(42);
        let snapshot = decode_state_packet(&packet).expect("状态包应可解析");
        assert!(snapshot.linked);
        assert_eq!(snapshot.batteryVolt, 3.8);
        assert_eq!(snapshot.controlThrust, 0.0);
    }

    #[test]
    fn state_packet_rejects_short_input() {
        assert!(decode_state_packet(&[0u8; 4]).is_err());
    }
}
