#!/bin/bash

# 定义目录列表
directories=("upload1" "upload2" "upload3" "upload4" "upload5")

# 遍历每个目录
for dir in "${directories[@]}"; do
  # 使用循环删除文件
  for i in {1..5}; do
    filename="$dir/${dir}_text_${i}.txt"
    # 检查文件是否存在，如果存在则删除
    if [ -f "$filename" ]; then
      rm -f "$filename"
      echo "Deleted $filename"
    else
      echo "$filename does not exist"
    fi
  done
done

echo "All specified files have been attempted for deletion."
