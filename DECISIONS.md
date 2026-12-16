# Decisions

Minh makes every decision in this file. The AI researched options for some of
them; the research is recorded in `AI_LOG.md`.

| ID | Decision | Choice | Reason |
|---|---|---|---|
| D1 | Build system | CMake | Standard for C++, and CTest comes with it. |
| D2 | Language standard | C++20 | Modern standard, supported by GCC 13. |
| D3 | JSON parser | nlohmann/json v3.12.0, fetched by CMake `FetchContent` and pinned by SHA-256 | The most readable API. `at()` throws on missing keys. It can also write JSON. |
| D4 | Tests | Plain `assert`, run through CTest | Simple and readable. GoogleTest can replace it later if needed. |
| D5 | Algorithm | Breadth-first search (BFS) | Shortest path guaranteed with equal step costs, O(N) time, the least code. |
| D6 | Coordinates | `(x, y)`: x is the column, y is the row, origin top-left | Matches the editor's left-to-right, top-to-bottom tile order. |
| D6 | Start tile in output | Included: `[start, ..., target]` | The output shows the whole route. If start equals target, the output is `[start]`. |
| D7 | Command line | `pathfinder <map.json>` reads start and target from the map. `--start x,y` and `--target x,y` override them. `--random` picks both at random from ground tiles, and `--seed N` makes the pick repeatable. | Covers both of the PDF's modes: user-defined and random. |
| D8 | Exit codes | 0 means a path was found. 1 means bad input: the map is broken or an argument is wrong. 2 means the map is valid but the target cannot be reached. Every error message says which of these happened, and why. | A caller can tell a broken map from an unreachable target. |
| D11 | Layering | Option B. `core` holds the grid and BFS and has no dependencies. `io` loads and renders maps, and is the only place JSON is used. `app` is the command-line program. Headers are public, under `include/`. | Each unit can be tested on its own. The compiler enforces that `core` never touches JSON. Core can be reused as a library. |
| D12 | Unknown tile values | Error: the map is refused. | Strict. A value the spec doesn't define is a broken map, not a guess. |
| D13 | Which layer | The layer named `"world"`. If there is no such layer, layer 0. | The spec defines only one layer. |
| D14 | Minimum map size | Maps smaller than 32x32 are rejected by the loader. The core `Grid` accepts any size, so unit tests can use tiny maps. | Enforces the PDF's "at least 32x32". |
| D15 | Which tileset | The one whose `name` matches the layer's `tileset` field. If the layer names a tileset that does not exist, the map is rejected. A layer with no `tileset` field uses the first tileset. | Layer and tileset must correspond, so the tile size, and therefore the grid size, is right. Found in review as W2. |
| D16 | Several problems in one file | Only the first problem is reported. The checks run in a fixed order: layer, tileset, size, minimum size, data, tiles. | Simple code, like a compiler stopping at the first error. Found in review as W4. |
