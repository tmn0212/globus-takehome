#!/usr/bin/env bash
# run_samples.sh
# Runs the pathfinder on every map in samples/ and prints the drawn map, the
# path and the exit code for each, so the results can be checked by eye.
# Exit codes: 0 path found, 1 bad input (map rejected), 2 no path.
# Run from the repo root after building:  tools/run_samples.sh [map.json ...]
set -u
bin=./build/src/app/pathfinder
[ -x "$bin" ] || { echo "build first: cmake -S . -B build && cmake --build build" >&2; exit 1; }
maps=("$@")
[ ${#maps[@]} -gt 0 ] || maps=(samples/*.json)
for m in "${maps[@]}"; do
    echo "=================================================================="
    echo "\$ $bin $m"
    "$bin" "$m"
    echo "--> exit code $?"
done
