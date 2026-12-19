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
node tests/examples.js --cf1037h > "$tmp/security.cpp"
"${CXX:-g++}" -std=c++17 -O2 "$tmp/security.cpp" -o "$tmp/security"
printf 'baa\n5\n1 2 ba\n2 3 a\n1 2 b\n2 3 aa\n1 3 b\n' | "$tmp/security" > "$tmp/result"
printf '%s\n' -1 aa ba -1 ba | cmp - "$tmp/result"
node tests/examples.js > "$tmp/examples.cpp"
"${CXX:-g++}" -std=c++17 -Isnippets "$tmp/examples.cpp" -o "$tmp/examples"
"$tmp/examples"
if [ "${1:-}" = "--standalone" ]; then
  mkdir "$tmp/programs"
  node tests/examples.js "$tmp/programs"
  for file in "$tmp"/programs/*.cpp; do
    "${CXX:-g++}" -std=c++17 "$file" -o "$tmp/run"
    "$tmp/run"
  done
  echo "Standalone programs OK"
fi
