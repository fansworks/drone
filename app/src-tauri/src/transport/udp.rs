//! UDP 传输实现。
//! 目标地址默认为飞控 AP 192.168.4.1:2390，也支持本地模拟设备。

use std::net::UdpSocket;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::Arc;
use std::thread::{self, JoinHandle};
use std::time::Duration;

use tauri::{AppHandle, Emitter};

use crate::error::AppError;
use crate::protocol::{decode_state_packet, CONTROL_PACKET_SIZE, STATE_PACKET_SIZE};

/// UDP 链路句柄。
pub struct UdpTransport {
    socket: UdpSocket,
    running: Arc<AtomicBool>,
    receiver: Option<JoinHandle<()>>,
}

impl UdpTransport {
    /// 连接目标飞控地址，并启动遥测接收线程。
    pub fn connect(app: AppHandle, host: &str, port: u16) -> Result<Self, AppError> {
        if host.trim().is_empty() {
            return Err(AppError::InvalidArgument("目标地址不能为空".into()));
        }

        let socket = UdpSocket::bind("0.0.0.0:0")?;
        socket.set_read_timeout(Some(Duration::from_millis(200)))?;
        socket.connect(format!("{}:{}", host, port))?;

        let running = Arc::new(AtomicBool::new(true));
        let receiver_socket = socket.try_clone()?;
        let receiver_flag = running.clone();
        let receiver = thread::spawn(move || {
            let mut buffer = [0u8; 128];
            while receiver_flag.load(Ordering::Relaxed) {
                match receiver_socket.recv(&mut buffer) {
                    Ok(len) if len >= STATE_PACKET_SIZE => {
                        if let Ok(snapshot) = decode_state_packet(&buffer[..STATE_PACKET_SIZE]) {
                            let _ = app.emit("telemetry", snapshot);
                        }
                    }
                    Ok(_) => {}
                    Err(error) if error.kind() == std::io::ErrorKind::TimedOut => continue,
                    Err(_) => break,
                }
            }
        });

        Ok(Self {
            socket,
            running,
            receiver: Some(receiver),
        })
    }

    /// 发送一个 8 字节控制包。
    pub fn send_control(&self, packet: [u8; CONTROL_PACKET_SIZE]) -> Result<(), AppError> {
        self.socket.send(&packet)?;
        Ok(())
    }

    /// 停止接收线程。
    pub fn disconnect(&mut self) {
        self.running.store(false, Ordering::Relaxed);
        if let Some(handle) = self.receiver.take() {
            let _ = handle.join();
        }
    }
}

impl Drop for UdpTransport {
    fn drop(&mut self) {
        self.disconnect();
    }
}
