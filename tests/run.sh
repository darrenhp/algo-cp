#!/usr/bin/env bash
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for header in snippets/*.hpp include/*.hpp; do
    echo "#include \"$header\"" | "${CXX:-c++}" -std=c++17 -I. -x c++ -fsyntax-only -
done
for source in tests/*.cpp; do
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -O2 "$source" -o "$tmp/test"
    "$tmp/test"
    echo "$source passed"
done
