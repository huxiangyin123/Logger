#!/bin/bash

# 定义目录列表
directories=("upload1" "upload2" "upload3" "upload4" "upload5")

# 遍历每个目录
for dir in "${directories[@]}"; do
  # 确保目录存在
  mkdir -p "$dir"
  
  # 在目录中创建5个文本文件
  for i in {1..5}; do
    # 构建完整的文件名
    filename="$dir/${dir}_text_${i}.txt"
    # 创建文件并写入内容
    echo "hello world" > "$filename"
    # 打印创建文件的消息（可选）
    echo "Created $filename"
  done
done

echo "All files have been created in the specified directories."
