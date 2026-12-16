#!/usr/bin/env bash
# run_samples.sh
# Runs the pathfinder on every map in samples/ (or the ones named) and prints
# the drawn map, the result and the exit code for each, so runs can be checked
# by eye. Exit code 0 (path found) is shown in green, anything else in red.
# Exit codes: 0 path found, 1 bad input (map rejected), 2 no path.
# Run from the repo root after building:  tools/run_samples.sh [map.json ...]
set -u
bin=./build/src/app/pathfinder
[ -x "$bin" ] || { echo "build first: cmake -S . -B build && cmake --build build" >&2; exit 1; }

if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
    bold=$'\033[1m'; green=$'\033[1;32m'; red=$'\033[1;31m'; reset=$'\033[0m'
else
    bold=""; green=""; red=""; reset=""
fi

maps=("$@")
[ ${#maps[@]} -gt 0 ] || maps=(samples/*.json)
pass=0; other=0
for m in "${maps[@]}"; do
    echo
    echo "${bold}━━━ $(basename "$m") ━━━${reset}"
    echo "\$ $bin $m"
    "$bin" "$m"
    code=$?
    case $code in
        0) echo "${green}exit 0: path found${reset}"; pass=$((pass + 1)) ;;
        1) echo "${red}exit 1: bad input, map rejected${reset}"; other=$((other + 1)) ;;
        2) echo "${red}exit 2: no path${reset}"; other=$((other + 1)) ;;
        *) echo "${red}exit $code: unexpected${reset}"; other=$((other + 1)) ;;
    esac
done
echo
echo "${bold}${#maps[@]} maps: ${green}${pass} path found${reset}${bold}, ${red}${other} rejected or no path${reset}"
