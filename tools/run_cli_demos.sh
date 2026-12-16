#!/usr/bin/env bash
# run_cli_demos.sh
# Runs the command-line options (D7) against the samples, one edge case per
# command, and prints each result and exit code. Exit code 0 is green,
# anything else red. Run from the repo root after building.
set -u
bin=./build/src/app/pathfinder
[ -x "$bin" ] || { echo "build first: cmake -S . -B build && cmake --build build" >&2; exit 1; }
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
    bold=$'\033[1m'; green=$'\033[1;32m'; red=$'\033[1;31m'; reset=$'\033[0m'
else
    bold=""; green=""; red=""; reset=""
fi

# Usage: tools/run_cli_demos.sh          all demos
#        tools/run_cli_demos.sh errors   only the rejected inputs (no maps, fits one screen)
mode=${1:-all}

# demo "<title>" args...   runs one command and prints its exit code.
demo() {
    local title=$1; shift
    echo
    echo "${bold}━━━ $title ━━━${reset}"
    echo "\$ pathfinder $*"
    "$bin" "$@"
    local code=$?
    if [ $code -eq 0 ]; then echo "${green}exit 0${reset}"; else echo "${red}exit $code${reset}"; fi
}

if [ "$mode" != errors ]; then
demo "user-defined start and target"         samples/take_home_project.json --start 0,25 --target 0,31
demo "override only the target"              samples/open_field.json --target 5,3
demo "E2: start equals target"               samples/open_field.json --start 7,7 --target 7,7
demo "random, repeatable with a seed"        samples/serpentine.json --random --seed 7
demo "E3 fixed by --target"                  samples/bad_no_target.json --target 31,31
fi
demo "E5: start on a wall"                   samples/serpentine.json --start 0,2
demo "E6: target outside the map"            samples/open_field.json --target 40,3
demo "E22: --random with one ground tile"    samples/one_ground_tile.json --random
demo "usage error: --random with --start"    samples/open_field.json --random --start 1,1
demo "usage error: bad position"             samples/open_field.json --start 3
[ "$mode" != errors ] && demo "help"         --help
