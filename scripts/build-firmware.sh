#!/usr/bin/env bash
# 封装 ESP-IDF 固件构建命令。
# 阶段一只使用 build 子命令，不执行 flash 与 monitor。
set -euo pipefail

TARGET="${1:-build}"

case "${TARGET}" in
    build)
        idf.py set-target esp32s3
        idf.py build
        ;;
    flash)
        echo "阶段一不做真机烧录；如需烧录请在真机阶段显式执行。" >&2
        exit 2
        ;;
    monitor)
        echo "阶段一不做真机验证；如需串口监控请在真机阶段显式执行。" >&2
        exit 2
        ;;
    *)
        echo "用法: $0 [build|flash|monitor]" >&2
        exit 1
        ;;
esac
