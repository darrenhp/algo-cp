#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
compiler=${CXX:-c++}
python3 tools/build.py --check
node tests/progress.js
node tests/fit.js
node tests/programs.js "$out"
node tests/catalog.js "$out" > "$out/examples.cpp"
node tools/combine.js monge_check monge_k_edges monge_partition > "$out/monge.hpp"
for file in ../../include/dp/*.hpp "$out/monge.hpp"; do
    case "$file" in
        */strict_chain_2d.hpp) std=23 ;;
        *) std=17 ;;
    esac
    "$compiler" -std=c++"$std" -x c++-header -fsyntax-only "$file"
done
for file in tests/*.cpp tests/stress/allocation.cpp tests/stress/grids.cpp tests/stress/sequences.cpp "$out"/*.cpp; do
    case "$file" in
        tests/ranges.cpp|"$out"/bundle*.cpp|"$out"/examples.cpp) std=23 ;;
        *) std=17 ;;
    esac
    "$compiler" -std=c++"$std" -O2 -I../../include/dp "$file" -o "$out/check"
    "$out/check"
done
python3 -m zipfile -e cp-dp-snippets.zip "$out"
diff -r ../../include/dp "$out/snippets"
python3 -m zipfile -e cp-dp-examples.zip "$out"
diff -r examples "$out/examples"
