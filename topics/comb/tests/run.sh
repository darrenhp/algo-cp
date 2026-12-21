#!/usr/bin/env bash
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
node tests/bundle.cjs "$tmp/bundle"
python3 tests/standalone.py
python3 tests/cases.py
for header in ../../include/comb/*.hpp; do
    echo "#include \"$header\"" | "${CXX:-c++}" -std=c++23 -I. -x c++ -fsyntax-only -
done
for source in tests/*.cpp; do
    "${CXX:-c++}" -std=c++23 -Wall -Wextra -O2 "$source" -o "$tmp/test"
    "$tmp/test"
    echo "$source passed"
done
for source in tests/review.cpp tests/interfaces.cpp tests/counting_models.cpp tests/series_paths.cpp tests/algebra_models.cpp tests/half_gcd.cpp tests/coverage.cpp tests/multivariate.cpp; do
    "${CXX:-c++}" -std=c++23 -DNDEBUG -O2 "$source" -o "$tmp/release"
    "$tmp/release"
done
echo "release-mode checks passed"
