#!/usr/bin/env bash
# usage: ./new.sh 3   or   ./new.sh 3b
set -euo pipefail

[[ ${1-} =~ ^([0-9]+)([a-z]*)$ ]] || { echo "usage: $0 DAY[letter]" >&2; exit 2; }
n=$((10#${BASH_REMATCH[1]}))
suffix=${BASH_REMATCH[2]}
base=$(printf %02d "$n")
d=$base$suffix

dir=days/$d

# a variant starts as a copy of the original day
if [ -n "$suffix" ] && [ -d "days/$base" ] && [ ! -d "$dir" ]; then
  cp -r "days/$base" "$dir"
fi

mkdir -p "$dir"
[ -f "$dir/solve.c" ] || cp template.c "$dir/solve.c"
touch "$dir/example.txt" "$dir/expected.txt"
[ -s "$dir/input.txt" ] || curl -fsS -o "$dir/input.txt" \
  -A "github.com/sdhuys/aoc2026-c stijndhuys@hotmail.com" \
  -b "session=$(cat .session)" \
  "https://adventofcode.com/2026/day/$n/input"