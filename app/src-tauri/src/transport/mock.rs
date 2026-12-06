//! 本地 UDP 模拟飞控。
//! 绑定 127.0.0.1:2390，收到控制包后回传固定格式的状态包，用于无真机验证。

use std::net::UdpSocket;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::Arc;
use std::thread::{self, JoinHandle};
use std::time::Duration;

use crate::error::AppError;
use crate::protocol::{build_mock_state_packet, CONTROL_PACKET_SIZE};

/// 模拟设备句柄。
pub struct MockDevice {
    running: Arc<AtomicBool>,
    worker: Option<JoinHandle<()>>,
}

impl MockDevice {
    /// 启动本地模拟设备。
    pub fn start(port: u16) -> Result<Self, AppError> {
        let socket = UdpSocket::bind(("127.0.0.1", port))?;
        socket.set_read_timeout(Some(Duration::from_millis(200)))?;

        let running = Arc::new(AtomicBool::new(true));
        let flag = running.clone();
        let worker = thread::spawn(move || {
            let mut buffer = [0u8; 128];
            let mut tick = 0u64;
            while flag.load(Ordering::Relaxed) {
                match socket.recv_from(&mut buffer) {
                    Ok((len, peer)) if len >= CONTROL_PACKET_SIZE => {
                        tick += 1;
                        let state = build_mock_state_packet(tick);
                        let _ = socket.send_to(&state, peer);
                    }
                    Ok(_) => {}
                    Err(error) if error.kind() == std::io::ErrorKind::TimedOut => continue,
                    Err(_) => break,
                }
            }
        });

        Ok(Self {
            running,
            worker: Some(worker),
        })
    }

    /// 停止模拟设备。
    pub fn stop(&mut self) {
        self.running.store(false, Ordering::Relaxed);
        if let Some(handle) = self.worker.take() {
            let _ = handle.join();
        }
    }
}

impl Drop for MockDevice {
    fn drop(&mut self) {
        self.stop();
    }
}
