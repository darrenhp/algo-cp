#!/bin/sh
# Publish only the generated files, without changing the working tree or index.
set -eu
cd "$(dirname "$0")/.."
python3 -B scripts/build.py
temp=$(mktemp -d)
trap 'rm -rf "$temp"' EXIT
ref=refs/heads/gh-pages
set --
if [ -n "$(git ls-remote origin "$ref")" ]; then
    git fetch origin "$ref"
    set -- -p "$(git rev-parse FETCH_HEAD)"
fi
export GIT_INDEX_FILE="$temp/index"
git add -f -- dist
tree=$(git write-tree --prefix=dist/)
commit=$(git commit-tree "$tree" "$@" -m "Build Algo CP from $(git rev-parse --short HEAD)")
git push origin "$commit:$ref"
