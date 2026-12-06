#!/bin/sh
# 把移植成果铺回一棵干净的 6.18 内核树。
#
# 用法：
#   ./apply.sh /path/to/linux-6.18
#
# 做两件事：
#   1. 把 new-files/ 里的新增源码按相对路径拷进树
#   2. 按编号顺序应用 patches/ 下的补丁
#
# 任一步失败都会停下并给出具体文件名，不会静默跳过。

set -u

TREE="${1:-}"
if [ -z "$TREE" ]; then
    echo "用法: $0 <内核树根目录>" >&2
    exit 2
fi
if [ ! -d "$TREE" ]; then
    echo "错误: 目录不存在: $TREE" >&2
    exit 2
fi
if [ ! -f "$TREE/Makefile" ] || [ ! -d "$TREE/drivers" ]; then
    echo "错误: $TREE 看起来不是内核源码树（缺 Makefile 或 drivers/）" >&2
    exit 2
fi

HERE=$(cd "$(dirname "$0")" && pwd)

# 校验补丁完整性
if [ -f "$HERE/patches.sha256" ]; then
    if command -v sha256sum >/dev/null 2>&1; then
        if ! (cd "$HERE" && sha256sum -c patches.sha256 >/dev/null 2>&1); then
            echo "错误: 补丁校验和不匹配，文件可能损坏" >&2
            (cd "$HERE" && sha256sum -c patches.sha256 2>&1 | grep -v ': OK$') >&2
            exit 3
        fi
        echo "补丁校验和: OK"
    fi
fi

# 1. 拷贝新增文件
if [ -d "$HERE/new-files" ]; then
    COUNT=$(find "$HERE/new-files" -type f | wc -l | tr -d ' ')
    echo "拷贝 $COUNT 个新增文件..."
    if ! cp -a "$HERE/new-files/." "$TREE/"; then
        echo "错误: 拷贝新增文件失败" >&2
        exit 4
    fi
else
    echo "警告: 没有 new-files 目录，跳过" >&2
fi

# 2. 应用补丁
FAILED=""
for p in "$HERE"/patches/*.patch; do
    [ -f "$p" ] || continue
    name=$(basename "$p")
    if git -C "$TREE" apply --check "$p" 2>/dev/null; then
        if git -C "$TREE" apply "$p"; then
            echo "  应用 $name"
        else
            echo "  失败 $name（apply 阶段）" >&2
            FAILED="$FAILED $name"
        fi
    else
        echo "  失败 $name（check 阶段，可能有冲突）" >&2
        FAILED="$FAILED $name"
    fi
done

if [ -n "$FAILED" ]; then
    echo "" >&2
    echo "以下补丁未能应用:$FAILED" >&2
    echo "请确认内核树版本为 v6.18.39 / e08973117。" >&2
    exit 5
fi

echo ""
echo "完成。下一步:"
echo "  make ARCH=arm64 LLVM=1 O=out <defconfig>"
echo "  make -j\$(nproc) ARCH=arm64 LLVM=1 O=out Image"
