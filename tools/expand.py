"""展开本地头文件，生成可直接提交的 C++ 单文件。

在仓库根目录运行 python3 tools/expand.py examples/cut_circle.cpp > main.cpp
仅处理本库使用的双引号包含语句，原样保留标准库头文件。
"""
import re
import sys
from pathlib import Path

seen = set()


def expand(path):
    # 先统一路径，再按文件去重，防止多条依赖路径重复展开同一份代码。
    path = path.resolve()
    if path in seen:
        return
    seen.add(path)
    for line in path.read_text(encoding="utf-8").splitlines():
        match = re.fullmatch(r'\s*#include\s+"([^"]+)"\s*', line)
        if match:
            expand(path.parent / match[1])
        elif line.strip() != "#pragma once":
            print(line)


if __name__ == "__main__":
    expand(Path(sys.argv[1]))
