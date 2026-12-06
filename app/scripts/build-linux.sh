#!/usr/bin/env bash
# Ubuntu 构建脚本：生成 deb 与 AppImage，并复制到 build/app/linux。
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
APP_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
OUTPUT_DIR="${APP_DIR}/../../build/app/linux"

echo "开始构建 pyDrone Controller（Ubuntu）..."

if ! command -v cargo >/dev/null 2>&1; then
    echo "未找到 Rust 工具链，请先安装 rustup。" >&2
    exit 1
fi

cd "${APP_DIR}"
npm install
npm run tauri:build -- --bundles deb,appimage

mkdir -p "${OUTPUT_DIR}"
find "${APP_DIR}/src-tauri/target/release/bundle" -maxdepth 3 -type f \
    \( -name '*.deb' -o -name '*.AppImage' \) \
    -exec cp {} "${OUTPUT_DIR}/" \;

echo "Ubuntu 产物已复制到 ${OUTPUT_DIR}"
