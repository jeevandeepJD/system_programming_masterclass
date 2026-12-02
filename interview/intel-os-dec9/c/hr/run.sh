#!/bin/sh
# Usage: ./run.sh d1          run every test for day 1
#        ./run.sh d1 03       run one test and show the diff
#        ASAN=1 ./run.sh d1   AddressSanitizer + UBSan build, longer limit
#
# Like HackerRank: -O2 build, 2 s per test, PASS / WRONG / TLE / CRASH.

set -u
cd "$(dirname "$0")" || exit 1

day=${1:?usage: ./run.sh dN [test]}
one=${2:-}
src=$(ls "$day"-*.c 2>/dev/null | head -n 1)
[ -n "$src" ] || { echo "no source for $day"; exit 1; }
[ -d "tests/$day" ] || { echo "no tests for $day"; exit 1; }

bin=$(mktemp "${TMPDIR:-/tmp}/hr-$day.XXXXXX") || exit 1
out=$(mktemp "${TMPDIR:-/tmp}/hr-$day-out.XXXXXX") || exit 1
trap 'rm -f "$bin" "$out"' EXIT HUP INT TERM

limit=2
flags="-std=c17 -O2 -Wall -Wextra"
if [ "${ASAN:-0}" = 1 ]; then
	flags="$flags -g -fsanitize=address,undefined -fno-omit-frame-pointer"
	limit=20
fi

# shellcheck disable=SC2086
gcc $flags -o "$bin" "$src" -lm || exit 1

pass=0
total=0
for in in tests/"$day"/*.in; do
	name=$(basename "$in" .in)
	[ -n "$one" ] && [ "$name" != "$one" ] && continue
	total=$((total + 1))
	timeout "$limit" "$bin" <"$in" >"$out" 2>/dev/null
	rc=$?
	if [ "$rc" -eq 124 ]; then
		status="TLE   (Terminated due to timeout)"
	elif [ "$rc" -ne 0 ]; then
		status="CRASH (exit $rc)"
	elif cmp -s "$out" "tests/$day/$name.out"; then
		status="PASS"
		pass=$((pass + 1))
	else
		status="WRONG"
	fi
	printf '%s  %s\n' "$name" "$status"
	if [ -n "$one" ] && [ "$status" != PASS ] && [ "$rc" -eq 0 ]; then
		echo "--- expected"
		head -c 400 "tests/$day/$name.out"
		echo "--- got"
		head -c 400 "$out"
	fi
done
echo "$pass/$total passed"
[ "$pass" -eq "$total" ]
