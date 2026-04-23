#!/bin/bash

# 检查是否提供了命令行参数
if [ $# -eq 0 ]; then
    echo "使用方法: $0 <NCGS>"
    exit 1
fi

# 获取命令行参数作为新的SLAVES_XYZ值
NCGS=$1

# 检查提供的参数是否为整数
if ! [[ "$NCGS" =~ ^[0-9]+$ ]]; then
    echo "错误: NCGS 必须是一个非负整数"
    exit 1
fi

# 定义函数来从Makefile中提取OPEN_ARRAY路径
get_open_array_path() {
    # 使用grep和awk从Makefile中提取OPEN_ARRAY的值
    OPEN_ARRAY=$(grep -E '^OPEN_ARRAY\s*=' makefile | awk -F '=' '{print $2}' | xargs)
    if [ -z "$OPEN_ARRAY" ]; then
        echo "错误: 无法在Makefile中找到OPEN_ARRAY的定义"
        exit 1
    fi
}

# 保存当前工作目录
CURRENT_DIR=$(pwd)

# 获取OPEN_ARRAY路径
get_open_array_path

# 进入OPEN_ARRAY目录并执行bsub_warp_openarray.sh
cd "$OPEN_ARRAY" || { echo "错误: 无法进入目录 $OPEN_ARRAY"; exit 1; }
bash bsub_warp_openarray.sh "$NCGS" || { echo "错误: 执行bsub_warp_openarray.sh失败"; exit 1; }

# 返回原始工作目录
cd "$CURRENT_DIR" || { echo "错误: 无法返回到原始目录 $CURRENT_DIR"; exit 1; }

# 清理并编译项目
make clean && make -j || { echo "错误: 编译过程中出现问题"; exit 1; }

echo "已完成编译，准备提交作业"

