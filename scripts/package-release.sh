#!/usr/bin/env bash
# 汇总阶段一可交付产物：文档、主机测试报告与固件编译产物。
# 不打包真机验证结果，因为阶段一不做真机验证。
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
RELEASE_DIR="${ROOT_DIR}/build/release"

mkdir -p "${RELEASE_DIR}/docs" "${RELEASE_DIR}/firmware" "${RELEASE_DIR}/reports"

if [[ -d "${ROOT_DIR}/docs/book" ]]; then
    cp -R "${ROOT_DIR}/docs/book/." "${RELEASE_DIR}/docs/"
fi

if compgen -G "${ROOT_DIR}/build/*.bin" > /dev/null; then
    cp "${ROOT_DIR}"/build/*.bin "${RELEASE_DIR}/firmware/"
fi

echo "阶段一发布目录已生成: ${RELEASE_DIR}"
