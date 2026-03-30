#!/bin/bash
chmod +x clean_zone_ids.sh
echo "========================================"
echo "  Linux Zone.Identifier 清理工具"
echo "========================================"
echo "当前目录: $(pwd)"
echo ""

echo "正在搜索 :Zone.Identifier 文件..."
count=0

# 使用 find 命令递归查找并删除
find . -name "*:Zone.Identifier" -type f | while read -r file; do
    echo "删除: $file"
    rm -f "$file"
    ((count++))
done

echo ""
echo "========================================"
echo "清理完成！"
echo "共删除了 $count 个 Zone.Identifier 文件"
echo "========================================"