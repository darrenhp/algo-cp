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
node - <<'JS' > "$tmp/examples.cpp"
const fs = require('fs')
eval(fs.readFileSync('examples.js','utf8') + `
console.log('#include <bits/stdc++.h>')
for(const file of Object.keys(examples)) console.log('#include "' + file + '.hpp"')
console.log('int main(){')
for(const code of Object.values(examples)) console.log('{',code,'\\n}')
console.log('}')
`)
JS
"${CXX:-g++}" -std=c++17 -Isnippets "$tmp/examples.cpp" -o "$tmp/examples"
"$tmp/examples"
