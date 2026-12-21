#!/bin/sh
# 从任意目录运行本脚本。设置 SANITIZE=1 可同时检查越界访问和未定义行为。
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
compile() {
    "${CXX:-c++}" -std=c++23 -O2 -Wall -Wextra -Werror "$@"
}
# 每个头文件独立编译，检查是否漏写依赖。
for header in ../../include/geometry/*.hpp; do
    printf '#include "%s"\n' "$header" | compile -x c++ -fsyntax-only -
done
# 成员方法必须能单头文件实例化，并能跨编译单元链接。
compile tests/members/*.cpp -o "$tmp/members"
"$tmp/members"
for test in tests/*.cpp; do
    if [ "${SANITIZE:-0}" = 1 ]; then
        compile -O1 -fsanitize=address,undefined -fno-sanitize-recover=all "$test" -o "$tmp/test"
    else
        compile "$test" -o "$tmp/test"
    fi
    "$tmp/test"
done
# 检查各验题入口合并为单文件后的语法，公开数据另用 oj-verify 运行。
for test in verify/*/*.cpp; do
    python3 tools/expand.py "$test" > "$tmp/main.cpp"
    case "$test" in
        verify/codeforces/*) compile "$tmp/main.cpp" -o "$tmp/$(basename "$test" .cpp)" ;;
        *) compile -fsyntax-only "$tmp/main.cpp" ;;
    esac
done
python3 tests/codeforces.py "$tmp"
# 实际运行示例，逐项核对输出。
for example in examples/*.cpp; do
    python3 tools/expand.py "$example" > "$tmp/main.cpp"
    compile "$tmp/main.cpp" -o "$tmp/$(basename "$example" .cpp)"
done
input='4
0 0
4 0
4 4
0 4'
[ "$(printf '1\n%s\n' "$input" | "$tmp/convex_hull")" = "$input" ]
[ "$(printf '%s\n0 0 4 4\n' "$input" | "$tmp/cut_circle")" = '8.000000000000 2.000000000000 2.000000000000 2.828427124746' ]
[ "$(printf '%s\n' "$input" | "$tmp/calipers")" = '6 16.000000000
0 1 2 3' ]
[ "$(printf '3\n0 0\n1 0\n2 0\n' | "$tmp/calipers")" = '1 0.000000000
NONE' ]
echo OK
