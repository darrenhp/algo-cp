#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
node tools/bundle.js --check
node tools/bundle.js --compact --dir "$tmp/bundles"
# 多次插入有共同依赖的生成文件，验证 include guard 和模板组合。
for h in "$tmp"/bundles/*.hpp; do
  echo "#include \"$h\""
done > "$tmp/all.cpp"
"${CXX:-g++}" -std=c++23 -fsyntax-only "$tmp/all.cpp"
for h in ../../include/string/*.hpp ../../include/string/modules/*.hpp; do
  echo "#include \"$h\"" | "${CXX:-g++}" -std=c++23 -x c++ -fsyntax-only -
done
for source in tests/*.cpp; do
  "${CXX:-g++}" -std=c++23 -O2 -I../../include/string "$source" -o "$tmp/test"
  "$tmp/test"
done
check_solution() {
  node tests/examples.js "--$1" > "$tmp/main.cpp"
  "${CXX:-g++}" -std=c++23 -O2 "$tmp/main.cpp" -o "$tmp/solve"
  printf '%b' "$2" | "$tmp/solve" > "$tmp/result"
  printf '%b' "$3" | cmp - "$tmp/result"
}
check_solution cf126b 'fixprefixsuffix\n' 'fix\n'
check_solution cf126b 'abcdabc\n' 'Just a legend\n'
check_solution cf1536b '3\n28\nqaabzwsxedcrfvtgbyhnujmiklop\n13\ncleanairactbd\n10\naannttoonn\n' 'ac\nf\nb\n'
check_solution cf873f '5\nababa\n00100\n' '5\n'
check_solution cf873f '5\nababa\n00000\n' '6\n'
check_solution cf873f '5\nababa\n11111\n' '0\n'
check_solution cf873f '4\nabcd\n0111\n' '1\n'
check_solution cf835d 'abba\n' '6 1 0 0\n'
check_solution cf835d 'abacaba\n' '12 4 1 0 0 0 0\n'
check_solution cf1037h 'baa\n5\n1 2 ba\n2 3 a\n1 2 b\n2 3 aa\n1 3 b\n' '-1\naa\nba\n-1\nba\n'
check_solution cf163e '8 2\na\naa\n?aaa\n-2\n-2\n?aaa\n+2\n+2\n?aaa\n?bbb\n' '5\n3\n5\n0\n'
check_solution cf1207g '3\n1 a\n2 1 a\n2 1 b\n4\n1 a\n2 a\n3 a\n3 aa\n' '1\n2\n1\n0\n'
check_solution cf932g 'abbababababbab\n' '3\n'
check_solution cf906e 'abxcd\nbaxdc\n' '2\n1 2\n4 5\n'
check_solution cf666e 'zaaz\n3\naaa\naa\naaa\n3\n1 3 2 3\n2 3 2 3\n2 3 1 2\n' '1 2\n3 2\n2 0\n'
check_solution cf700e '11\nabracadabra\n' '3\n'
check_solution nc299150 'ababbababbabababbabababbababbaba\n' '8\n'
check_solution nc135365f '3\n2\nabc\na x\nbc a\n1\na\na a\n3\naba\na ab\nba a\na ba\n' '3 1\n1 2\n7 2\n'
echo "Standalone CF and Nowcoder solutions OK"
node tests/examples.js > "$tmp/examples.cpp"
"${CXX:-g++}" -std=c++23 -I../../include/string "$tmp/examples.cpp" -o "$tmp/examples"
"$tmp/examples"
if [ "${1:-}" = "--standalone" ]; then
  mkdir "$tmp/programs"
  node tests/examples.js "$tmp/programs"
  for file in "$tmp"/programs/*.cpp; do
    "${CXX:-g++}" -std=c++23 "$file" -o "$tmp/run"
    "$tmp/run"
  done
  echo "Standalone programs OK"
fi
