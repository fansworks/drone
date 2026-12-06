#!/usr/bin/env bash
# Android 构建脚本：生成 APK 并复制到 build/app/android。
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
APP_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
OUTPUT_DIR="${APP_DIR}/../../build/app/android"

echo "开始构建 pyDrone Controller（Android）..."

if [[ -z "${ANDROID_HOME:-}" && -z "${ANDROID_SDK_ROOT:-}" ]]; then
    echo "未检测到 Android SDK，请设置 ANDROID_HOME 或 ANDROID_SDK_ROOT。" >&2
    exit 1
fi

cd "${APP_DIR}"
npm install

if [[ ! -d "${APP_DIR}/src-tauri/gen/android" ]]; then
    npm run tauri android init
fi

npm run tauri android build -- --features desktop

mkdir -p "${OUTPUT_DIR}"
find "${APP_DIR}/src-tauri/gen/android" -type f -name '*.apk' \
    -exec cp {} "${OUTPUT_DIR}/" \;

echo "Android 产物已复制到 ${OUTPUT_DIR}"
