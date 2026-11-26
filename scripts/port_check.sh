#!/bin/bash
echo "===== 端口检测 $(date '+%Y-%m-%d %H:%M:%S') ====="
for p in 4466 8909; do
  if (echo >/dev/tcp/127.0.0.1/$p) 2>/dev/null; then
    echo "端口 $p : 开放"
  else
    echo "端口 $p : 关闭"
  fi
done
echo "===== 检测完成 ====="
