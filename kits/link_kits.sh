#!/usr/bin/env bash
# 在 ~/ 下创建指向本仓库 kits 目录的软链接：~/kits -> <repo>/kits
#
# 用法：
#   ./kits/link_kits.sh            # 创建 ~/kits
#   ./kits/link_kits.sh --force    # 若 ~/kits 已存在（非软链或指向别处），强制覆盖
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd -P)"
SRC_DIR="$SCRIPT_DIR"
LINK="$HOME/kits"

FORCE=0
if [ "${1:-}" = "--force" ]; then
    FORCE=1
fi

if [ ! -d "$SRC_DIR" ]; then
    echo "[link_kits] 源目录不存在: $SRC_DIR" >&2
    exit 1
fi

# 已存在的情况处理
if [ -L "$LINK" ]; then
    current="$(readlink "$LINK")"
    if [ "$current" = "$SRC_DIR" ]; then
        echo "[link_kits] 软链已存在且指向正确: $LINK -> $current"
        exit 0
    fi
    if [ "$FORCE" -eq 1 ]; then
        echo "[link_kits] 覆盖已有软链: $LINK -> $current"
        rm -f "$LINK"
    else
        echo "[link_kits] $LINK 已指向 $current，使用 --force 覆盖" >&2
        exit 1
    fi
elif [ -e "$LINK" ]; then
    if [ "$FORCE" -eq 1 ]; then
        echo "[link_kits] 覆盖已存在的 $LINK"
        rm -rf "$LINK"
    else
        echo "[link_kits] $LINK 已存在（非软链），使用 --force 覆盖" >&2
        exit 1
    fi
fi

ln -s "$SRC_DIR" "$LINK"
echo "[link_kits] 已创建软链: $LINK -> $SRC_DIR"
