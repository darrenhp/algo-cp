#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
compiler=${CXX:-c++}
node tests/catalog.js > "$out/examples.cpp"
for file in snippets/*.hpp; do
    "$compiler" -std=c++17 -x c++-header -fsyntax-only "$file"
done
for file in tests/*.cpp "$out/examples.cpp"; do
    "$compiler" -std=c++17 -O2 -Isnippets "$file" -o "$out/check"
    "$out/check"
done
python3 -m zipfile -e cp-dp-snippets.zip "$out"
diff -r snippets "$out/snippets"
