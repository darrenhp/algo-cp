#!/bin/sh
set -eu
lc=$(cd "${1:?Pass the path to library-checker-problems}" && pwd)
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for name in suffixarray number_of_substrings aho_corasick sparse_ac eertree zalgorithm enumerate_palindromes lyndon_factorization runenumerate range_kth_smallest static_range_frequency; do
  task=$name
  driver=$name
  folder=string
  set --
  if [ "$name" = sparse_ac ]; then
    task=aho_corasick
    driver=$task
    set -- -DSPARSE
  fi
  case $name in
    range_kth_smallest) folder=data_structure ;;
    static_range_frequency) folder=data_structure; driver=range_kth_smallest; set -- -DFREQUENCY ;;
  esac
  "${CXX:-g++}" -std=c++23 -O2 -Isnippets "$@" "verify/$driver.cpp" -o "$tmp/run"
  n=0
  for input in "$lc/$folder/$task/in/"*.in; do
    case_id=$(basename "$input" .in)
    "$tmp/run" < "$input" > "$tmp/result"
    cmp "$lc/$folder/$task/out/$case_id.out" "$tmp/result"
    n=$((n + 1))
  done
  echo "$name OK ($n)"
done
# 最短递推可能不唯一，交给题库的 checker 校验。
task=find_linear_recurrence
dir="$lc/other/$task"
"${CXX:-g++}" -std=c++23 -O2 -Isnippets "verify/$task.cpp" -o "$tmp/run"
n=0
for input in "$dir/in/"*.in; do
  "$tmp/run" < "$input" > "$tmp/result"
  "$dir/checker" "$input" "$tmp/result" "$dir/out/$(basename "$input" .in).out"
  n=$((n + 1))
done
echo "$task OK ($n)"
