# RTS pathfinder

This program finds the shortest path for a battle unit on a grid map, from its
start tile to its target tile. The unit moves one tile per step, only up, down,
left or right. Maps are JSON files from the
[RiskyLab Tilemap Editor](https://riskylab.com/tilemap).

It is written in C++20, built with CMake, and tested with CTest.

**Status:** work in progress. The map loader and the BFS search are done and
tested. The full command line (see `DECISIONS.md`, D7) is not written yet.

## Build and run

You need CMake 3.20 or newer and a C++20 compiler (GCC 13 is tested). The
first configure downloads nlohmann/json, so it needs internet access.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/src/app/pathfinder samples/take_home_project.json
```

The program draws the map with the path on it. It then prints three things:

- The number of steps.
- The moves, grouped by direction, for example `→15 ↓20 →2 ↑20 →14`.
- The path as `(x,y)` positions, from start to target. x is the column and y is the row, counted from the
top-left corner.

Example output, for `samples/zero_tile_blocks.json` (some rows cut):

```
    0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
  5 S─────────────────────────────┐ ██┌───────────────────────────T
  6 · · · · · · · · · · · · · · · │ ██│ · · · · · · · · · · · · · ·
 25 · · · · · · · · · · · · · · · └───┘ · · · · · · · · · · · · · ·
path found: 71 steps
moves: →15 ↓20 →2 ↑20 →14
```

The symbols are `·` ground, `██` wall, `S` start, `T` target, and lines for
the path. Colour is used when the output is a terminal. Set `NO_COLOR=1` to
turn it off. The green and red status lines go to stdout and stderr.

## Exit codes

| Code | Meaning |
|---|---|
| 0 | A path was found and printed. |
| 1 | The input is wrong: the map is broken, or an argument is missing. |
| 2 | The map is valid, but the target cannot be reached. |

## Layout

The code has three layers. Each layer may only use the layers below it.

```
┌──────────────────────────────────────────────┐
│ app   src/app/       command-line program    │
├──────────────────────────────────────────────┤
│ io    src/io/        map files (uses JSON)   │
├──────────────────────────────────────────────┤
│ core  src/core/      grid + BFS (no deps)    │
└──────────────────────────────────────────────┘
```

Every folder in the repo:

| Path | What it holds |
|---|---|
| `include/pathfinder/core/` | Public headers of the core layer: `position.hpp`, `grid.hpp`, `bfs.hpp`. |
| `include/pathfinder/io/` | Public headers of the io layer: `map_loader.hpp`, `render.hpp`. |
| `src/core/` | `grid.cpp` and `bfs.cpp`. Links nothing. |
| `src/io/` | `map_loader.cpp`, the only file that uses the JSON library, and `render.cpp`, which draws the map and path in colour. |
| `src/app/` | `main.cpp`, the command-line program. |
| `tests/core/` | `test_grid.cpp`, `test_bfs.cpp`, and the `ascii_grid.hpp` helper. |
| `tests/io/` | `test_map_loader.cpp`, `test_render.cpp`. |
| `samples/` | Sample maps. See "Sample maps" below. |
| `tools/` | `make_samples.py` regenerates the samples. `run_samples.sh` runs them all. |

These are the files at the top of the repo:

| File | What it holds |
|---|---|
| `CMakeLists.txt` | Top-level build. Each layer and `tests/` has its own `CMakeLists.txt`. |
| `REQUIREMENTS.md` | Requirements F1 to F12, N1 to N9, the grading criteria, and edge cases. |
| `DECISIONS.md` | Every design decision, D1 to D14, with the reason for each. |
| `ASSUMPTIONS.md` | Gaps in the spec, and the assumption made for each. |
| `AI_LOG.md` | Log of every AI interaction, as the task rules require. |

## Map format

The grid size is not stored in the file. It is worked out like this:

```
columns = canvas.width  / tilesets[0].tilewidth
rows    = canvas.height / tilesets[0].tileheight
```

The tiles are in `layers[].data`, stored row by row. The loader uses the layer
named `"world"`. If no layer has that name, it uses the first one.

| Value | Meaning |
|---|---|
| `-1` | Ground, walkable |
| `3` | Elevated terrain, a wall |
| `0` | A wall (assumption A2) |
| `8.1` or `8.3` | The unit's start. It stands on ground (assumption A1). |
| `0.5` | The target. It is on ground. |

The loader refuses any other value. It also refuses maps smaller than 32x32,
and a map with more than one start or more than one target.

## Tests

Each unit has its own test program. They use plain `assert` and run under
CTest.

| Test | What it covers |
|---|---|
| `test_grid` | Indexing, bounds, walls, a non-square map, bad sizes |
| `test_bfs` | A hand-checked path, shortest length, detours, no path, start equals goal, endpoints on walls or outside the map, determinism |
| `test_map_loader` | The example file, every tile code, layer choice, and each way a map can be broken |
| `test_render` | The exact text drawn for a small map, the colour switch, and the move summary |

## Sample maps

`tools/run_samples.sh` runs every sample, or the ones you name. It prints the
drawn map, the path and the exit code. The step counts below were checked
against an independent BFS written in Python.

| File | What it shows | Expected |
|---|---|---|
| `take_home_project.json` | The example from the task. Tile `0` is a wall (A2), which seals off the target. | no path, exit 2 |
| `open_field.json` | No walls, corner to corner | 62 steps, exit 0 |
| `adjacent.json` | Target next to the start | 1 step, exit 0 |
| `serpentine.json` | Walls with alternating gaps, forcing a zig-zag | 279 steps, exit 0 |
| `wide_40x32.json` | Non-square map, one gap in a wall | 71 steps, exit 0 |
| `walled_off.json` | Target sealed inside a ring of walls | no path, exit 2 |
| `zero_tile_blocks.json` | A wall with two gaps. The near gap is plugged by tile `0`, which is a wall under A2, so the unit takes the far gap. | 71 steps, exit 0 |
| `bad_unknown_value.json` | Tile value `7` | rejected, exit 1 |
| `bad_two_starts.json` | Two start tiles | rejected, exit 1 |
| `bad_too_small_16x16.json` | 16x16 map | rejected, exit 1 |
| `bad_no_target.json` | No target tile | rejected, exit 1 |
| `bad_size_mismatch.json` | 1023 tiles for a 32x32 map | rejected, exit 1 |
| `bad_not_json.json` | Broken JSON syntax | rejected, exit 1 |

## Third-party libraries

| Library | Version | Licence | Use |
|---|---|---|---|
| [nlohmann/json](https://github.com/nlohmann/json) | 3.12.0 | MIT | Parsing map files. Fetched by CMake `FetchContent` and pinned by SHA-256. |
