#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for h in snippets/*.hpp; do
  echo "#include \"$h\"" | "${CXX:-g++}" -std=c++17 -x c++ -fsyntax-only -
done
for source in tests/*.cpp; do
  "${CXX:-g++}" -std=c++17 -O2 -Isnippets "$source" -o "$tmp/test"
  "$tmp/test"
done
node tests/examples.js > "$tmp/examples.cpp"
"${CXX:-g++}" -std=c++17 -Isnippets "$tmp/examples.cpp" -o "$tmp/examples"
"$tmp/examples"
