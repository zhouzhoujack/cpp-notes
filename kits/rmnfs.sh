#!/bin/bash
# 自动检测并删除被占用的 .nfs 文件

TARGET_DIR=$1

echo "scan: $TARGET_DIR"

# 找出所有 .nfs 文件
nfs_files=$(find "$TARGET_DIR" -type f -name ".nfs*")

echo "发现以下 .nfs 文件："
echo "$nfs_files"

for f in $nfs_files; do
    echo "检查文件: $f"
    pids=$(lsof "$f" 2>/dev/null | awk 'NR>1 {print $2}' | sort -u)
    for pid in $pids; do
        echo "文件被进程 PID=$pid 占用，尝试结束..."
        kill -9 "$pid" && echo "已结束进程 $pid" || echo "无法结束进程 $pid"
    done
done

echo "尝试删除所有 .nfs 文件..."
find "$TARGET_DIR" -type f -name ".nfs*" -delete
echo "清理完成"
