# RTS pathfinder

This program finds the shortest path for a battle unit on a grid map, from its
start tile to its target tile. The unit moves one tile per step, only up, down,
left or right. Maps are JSON files from the
[RiskyLab Tilemap Editor](https://riskylab.com/tilemap).

It is written in C++20, built with CMake, and tested with CTest.


## Build and run

You need CMake 3.21 or newer and a C++20 compiler (GCC 13 is tested). The
first configure downloads nlohmann/json, so it needs internet access.

The map is drawn with Unicode characters, so use a UTF-8 terminal. Most Linux
and macOS terminals already are. If you see garbled symbols, set a UTF-8 locale
such as `export LANG=C.UTF-8`.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/src/app/pathfinder samples/open_field.json
```

### Options

```
pathfinder <map.json> [options]
  --start x,y    use this start instead of the map's start tile
  --target x,y   use this target instead of the map's target tile
  --random       pick start and target at random from ground tiles
  --seed N       seed for --random, so a run can be repeated
  -h, --help     show this help
```

Without options, the start and target come from the map's `8.x` and `0.5`
tiles. Positions are `x,y`, where x is the column and y is the row.

Examples:

```sh
./build/src/app/pathfinder samples/take_home_project.json --start 0,25 --target 0,31
./build/src/app/pathfinder samples/serpentine.json --random --seed 7
tools/run_samples.sh        # every sample map
tools/run_cli_demos.sh      # every command-line edge case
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
| `src/app/` | `cli.hpp/.cpp`, the option rules, and `main.cpp`, the program. |
| `tests/core/` | `test_grid.cpp`, `test_bfs.cpp`, and the `ascii_grid.hpp` helper. |
| `tests/io/` | `test_map_loader.cpp`, `test_render.cpp`. |
| `tests/app/` | `test_cli.cpp`. |
| `samples/` | Sample maps. See "Sample maps" below. |
| `examples/` | `library_usage.cpp`, how to call the libraries from your own code. |
| `tools/` | `make_samples.py` regenerates the samples. `run_samples.sh` runs them all. `run_cli_demos.sh` runs the command-line edge cases. |

These are the files at the top of the repo:

| File | What it holds |
|---|---|
| `CMakeLists.txt` | Top-level build. Each layer and `tests/` has its own `CMakeLists.txt`. |
| `REQUIREMENTS.md` | Requirements F1 to F12, N1 to N9, the grading criteria, and edge cases. |
| `DECISIONS.md` | Every design decision, D1 to D14, with the reason for each. |
| `ASSUMPTIONS.md` | Gaps in the spec, and the assumption made for each. |
| `AI_LOG.md` | Log of every AI interaction, as the task rules require. |
| `WEAKSPOTS.md` | Weak spots found in review, and whether each was fixed, decided or documented. |

## Using it as a library

The command-line program is a thin layer on top of two libraries. Another
program, such as a game engine, can link them directly.

| Target | Header | Gives you | Depends on |
|---|---|---|---|
| `pathfinder::core` | `pathfinder/core/grid.hpp`, `bfs.hpp`, `position.hpp` | `Grid`, `find_path` | nothing |
| `pathfinder::io` | `pathfinder/io/map_loader.hpp`, `render.hpp` | `load_map_file`, `render_map` | core. JSON is used privately and never appears in a header. |

### Adding it to a CMake project

```cmake
add_subdirectory(pathfinder)        # this repo
target_link_libraries(my_game PRIVATE pathfinder::core)   # or pathfinder::io
```

When the repo is added as a subdirectory, only the libraries are built. The
program, tests and example are skipped.

### The API

```cpp
#include "pathfinder/core/bfs.hpp"

using namespace pathfinder;
const core::Tile G = core::Tile::Ground, W = core::Tile::Wall;
core::Grid grid(3, 3, {G, G, W,
                       G, W, G,
                       G, G, G});            // row by row, index = y * width + x

std::optional<core::Path> path = core::find_path(grid, {0, 0}, {2, 1});
if (path) { /* path->front() is the start, path->back() is the goal */ }
```

The full example is `examples/library_usage.cpp`. CTest builds and runs it, so
it always matches the code.

| Call | Returns | Fails how |
|---|---|---|
| `core::Grid(w, h, tiles)` | A grid | Throws `std::invalid_argument` if a size is 0 or less, or `tiles.size() != w*h` |
| `core::find_path(grid, start, goal)` | `std::optional<Path>`. The path includes both ends. | `std::nullopt` if there is no path, or if an end is on a wall or off the map. Throws only if memory runs out. |
| `io::load_map_file(path)` | `io::Map{grid, start, target}`. `start` and `target` are optional. | Throws `io::MapError`, whose message says what is wrong and where |
| `io::render_map(grid, &path, start, target, color)` | The map as text | Throws only if memory runs out |

Coordinates are `(x, y)`, with x as the column and y as the row, and `(0, 0)`
at the top-left. `find_path` takes O(width × height) time and memory per call.
It keeps no state between calls, so separate grids can be searched from
separate threads.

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
| `test_cli` | Option parsing, bad command lines, off-map and wall positions, random picks |
| `test_render` | The exact text drawn for a small map, the colour switch, and the move summary |

## Screenshots

| File | Shows |
|---|---|
| `docs/screenshots/run_samples.png` | `tools/run_samples.sh`: maps, paths and exit codes in colour |
| `docs/screenshots/cli_demos.png` | `tools/run_cli_demos.sh`: the command-line edge cases |

![run_samples](docs/screenshots/run_samples.png)
![cli_demos](docs/screenshots/cli_demos.png)

## Sample maps

The output of every run is saved as plain text in `samples/output/`, one
`.txt` file per map plus `cli_demos.txt`. `tools/run_samples.sh` runs every
sample, or the ones you name. It prints the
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
| `one_ground_tile.json` | Only one ground tile and no start or target. Use it with `--random` to see E22. | rejected, exit 1 |
| `bad_unknown_value.json` | Tile value `7` | rejected, exit 1 |
| `bad_two_starts.json` | Two start tiles | rejected, exit 1 |
| `bad_too_small_16x16.json` | 16x16 map | rejected, exit 1 |
| `bad_no_target.json` | No target tile | rejected, exit 1 |
| `bad_size_mismatch.json` | 1023 tiles for a 32x32 map | rejected, exit 1 |
| `bad_not_json.json` | Broken JSON syntax | rejected, exit 1 |

## Known limitations

| Limitation | Effect |
|---|---|
| The program uses `isatty` from `<unistd.h>` to decide on colour | It builds on Linux and macOS, but not with MSVC on Windows. The libraries have no such dependency. |
| The map is drawn with Unicode characters (`·`, `██`, `─`) | Needs a UTF-8 terminal. `NO_COLOR=1` turns off colour, not Unicode. |
| `find_path` allocates its working arrays on every call | Fine for one query. Planning many units every frame would need the arrays reused between calls. |
| Neighbours are tried in the order up, right, down, left | Among several equally short paths, one is always chosen the same way. The length is never affected. |
| Only one unit is supported | Multi-unit movement, the optional task, is not implemented. The core layer has no I/O, so a planner such as Cooperative A* could be added there. |

## Third-party libraries

| Library | Version | Licence | Use |
|---|---|---|---|
| [nlohmann/json](https://github.com/nlohmann/json) | 3.12.0 | MIT | Parsing map files. Fetched by CMake `FetchContent` and pinned by SHA-256. |
