#!/bin/sh
set -eu
lc=$(cd "${1:?Pass the path to library-checker-problems}" && pwd)
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for name in suffixarray number_of_substrings aho_corasick sparse_ac eertree zalgorithm enumerate_palindromes lyndon_factorization runenumerate; do
  task=$name
  set --
  if [ "$name" = sparse_ac ]; then
    task=aho_corasick
    set -- -DSPARSE
  fi
  "${CXX:-g++}" -std=c++17 -O2 -Isnippets "$@" "verify/$task.cpp" -o "$tmp/run"
  n=0
  for input in "$lc/string/$task/in/"*.in; do
    case_id=$(basename "$input" .in)
    "$tmp/run" < "$input" > "$tmp/result"
    cmp "$lc/string/$task/out/$case_id.out" "$tmp/result"
    n=$((n + 1))
  done
  echo "$name OK ($n)"
done
