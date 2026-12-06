fn main() {
    // 仅在启用 desktop feature 时执行 Tauri 构建脚本。
    // 默认 cargo test 只验证协议模块，避免依赖桌面系统库。
    if std::env::var_os("CARGO_FEATURE_DESKTOP").is_some() {
        println!("cargo:dev");
        tauri_build::build()
    }
}
