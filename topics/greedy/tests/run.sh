#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
compiler=("${CXX:-c++}" -std=c++23 -Wall -Wextra -O2 -I../../include/greedy)
for header in ../../include/greedy/*.hpp; do
  echo "#include \"$(basename "$header")\"" | "${compiler[@]}" -x c++ -fsyntax-only -
done
for src in tests/*.cpp; do
  "${compiler[@]}" "$src" -o "$tmp/check"
  "$tmp/check"
done
check(){
  "${compiler[@]}" "examples/$1.cpp" -o "$tmp/example"
  result=$(printf '%b' "$2" | "$tmp/example")
  [[ "$result" == "$3" ]] || { echo "$1: got $result, expected $3"; exit 1; }
}
check p3620 '4 2\n1 6 7 12' 10
check p1792 '4 2\n8 1 2 9' 10
check p1484 '3 2\n5 11 5' 11
check p5470 '1\n3 2 1\n9 1 7\n1 9 7' 32
check p3045 '2 1 8\n5 2\n10 3' 2
check p6631 '2\n4\n1 2 1 2\n4\n1 0 1 1' $'2\n2'
check cf865d '3\n1 3 5' 4
check cf1903d1 '2 2\n3 5\n0\n2' $'1\n5'
check color_basis '3 2\n0 1 10\n0 2 4\n1 1 3'  '2 7'
check p1016 '10 4 2 5 1\n4 2' '16.00'
check p1016 '10 2 2 5 0' 'No Solution'
check p2209 '2 5 3 10\n2 40\n5 10' 130
check dp_n '4\n3 2 4 1' 20
node --check web/theory.js
node --check web/notes.js
node --check web/lab.js
python3 tools/build.py
echo "Headers and examples passed"
