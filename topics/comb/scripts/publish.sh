#!/usr/bin/env bash
# Publish only the tested static output, without touching the working tree or its index.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
npm run build
npm test
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
touch dist/.nojekyll
parent=()
if [[ -n "$(git ls-remote --heads origin gh-pages)" ]]; then
    git fetch origin refs/heads/gh-pages
    parent=(-p "$(git rev-parse FETCH_HEAD)")
fi
tree=$(
    export GIT_INDEX_FILE="$tmp/index"
    git add -f -- dist
    git write-tree --prefix=dist/
)
commit=$(git commit-tree "$tree" ${parent[@]+"${parent[@]}"} -m "Publish CP Comb static library")
git push origin "$commit:refs/heads/gh-pages"
