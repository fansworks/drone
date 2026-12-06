#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

//! Tauri 应用主入口。
//! 业务逻辑位于 pydrone_controller_lib，便于后续测试与复用。

fn main() {
    pydrone_controller_lib::run()
}
