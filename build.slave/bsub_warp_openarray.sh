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

# 定义要修改的文件路径
FILE_PATH="fusion-kernels/common.h"

# 检查文件是否存在
if [ ! -f "$FILE_PATH" ]; then
    echo "错误: 文件 $FILE_PATH 不存在"
    exit 1
fi

# 使用sed命令更新#define SLAVES_XYZ 的值
sed -i "s/^#define SLAVES_XYZ .*/#define SLAVES_XYZ $NCGS/" "$FILE_PATH"

echo "已成功更新 #define SLAVES_XYZ 为 $NCGS 在文件 $FILE_PATH 中。"

cd fusion-kernels && rm -rf *.o && make -j && cd ..

rm -rf Operator.o && make oalib_obj -j20

echo "已重新编译OpenArray"