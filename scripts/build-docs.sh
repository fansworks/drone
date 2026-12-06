#!/usr/bin/env bash
# 构建 mdBook 中文文档并检查章节文件是否存在。
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DOCS_DIR="${ROOT_DIR}/docs"

if ! command -v mdbook >/dev/null 2>&1; then
    echo "未找到 mdbook，请先安装：https://rust-lang.github.io/mdBook/" >&2
    exit 1
fi

if [[ ! -f "${DOCS_DIR}/book.toml" ]]; then
    echo "缺少 docs/book.toml，文档迁移未完成。" >&2
    exit 1
fi

cd "${DOCS_DIR}"
mdbook build
