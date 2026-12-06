//! 统一错误类型。
//! 所有 Rust 命令错误都会映射为前端可显示的中文字符串。

use serde::Serialize;
use thiserror::Error;

#[derive(Debug, Error, Serialize)]
pub enum AppError {
    #[error("未连接到飞控")]
    NotConnected,
    #[error("链路已连接")]
    AlreadyConnected,
    #[error("无效参数：{0}")]
    InvalidArgument(String),
    #[error("传输错误：{0}")]
    Transport(String),
    #[error("当前平台不支持该功能：{0}")]
    Unsupported(String),
    #[error("内部状态错误：{0}")]
    State(String),
}

impl From<std::io::Error> for AppError {
    fn from(value: std::io::Error) -> Self {
        AppError::Transport(value.to_string())
    }
}
