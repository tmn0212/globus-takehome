# Weak spots

These are the weak spots found while reviewing the code. Each one has a status:

- **Fixed:** changed in the code, with a test.
- **Decided:** kept on purpose, recorded in `DECISIONS.md`.
- **Documented:** kept as it is, explained here and in the README's "Known
  limitations".

| ID | Area | Status |
|---|---|---|
| W1 | Loader: decimal sizes were silently truncated | Fixed |
| W2 | Loader: tileset not matched to the layer | Fixed, D15 |
| W3 | Loader: misleading message when `data` is not a list | Fixed |
| W4 | Loader: only the first error is reported | Decided, D16 |
| G1 | Grid: `index()` does not check bounds | Documented |
| B1 | BFS: working memory allocated on every call | Documented, with a plan for multi-unit |
| B2 | BFS: fixed neighbour order | Documented, no defect |
| R1 | Render: needs a UTF-8 terminal | Documented in the README |
| P1 | App: does not build with MSVC on Windows | Documented |

## W1: decimal sizes were truncated (fixed)

`get<int>()` turned a canvas width of `1024.5` into `1024` without any warning.
`read_int()` now rejects any size that is not a whole number in `int` range.
`test_map_loader` checks this.

## W2: tileset not matched to the layer (fixed)

The loader always read the tile size from `tilesets[0]`. It now uses the
tileset whose `name` matches the layer's `tileset` field. If the layer names a
tileset that does not exist, the map is rejected. `test_map_loader` checks this
with two tilesets of different sizes.

## W3: misleading message for bad `data` (fixed)

If `data` was not a list, the message reported a count that meant nothing. The
message now says `layer 'data' must be a list of tile values, got string`.

## W4: only the first error is reported (decided)

This is recorded as D16. The checks run in a fixed order and stop at the first
failure.

## G1: `index()` does not check bounds

`Grid::index(p)` assumes `p` is on the map. This is a documented precondition.
All 9 callers check first:

- `bfs.cpp` checks `is_walkable`.
- `render.cpp` checks `in_bounds`.

A new caller that skips the check would read the wrong tile. If that becomes a
worry, `index()` could have an `assert(in_bounds(p))`, which costs nothing in a
Release build.

## B1: BFS allocates working memory on every call

**Today.** Each `find_path` call builds a `parent` array with one entry per
tile, plus a queue, then frees them. On a 32x32 map that is 1024 entries, about
8 KB, which does not matter for one search.

**Why it matters for multi-unit.** The optional task moves many units at once.
The usual approach, Cooperative A* (Silver, 2005), plans the units one after
another, and plans again every few turns. That means many searches per frame,
each one allocating and freeing the same arrays.

**Plan when multi-unit is added:**

1. Add a reusable search context to `core`, for example
   `class PathSearch { std::vector<std::size_t> parent; std::vector<Position> queue; }`.
   It would allocate once per grid size, and `find_path(context, grid, ...)`
   would reset it, not reallocate.
2. Reset with a generation counter (store "visited in search number N"). That
   avoids clearing W×H entries before each search.
3. Multi-unit search runs in (x, y, time), not (x, y). The context then also
   holds a reservation table, which records which tile is taken at which time
   step. That table is what enforces "at most one unit per tile at any time".
4. Keep today's `find_path(grid, start, goal)` as a thin wrapper that creates a
   temporary context, so existing callers and tests do not change.

Steps 1 and 2 are a few dozen lines. Step 3 is the real multi-unit work.

## B2: fixed neighbour order (no defect)

Neighbours are tried in the order up, right, down, left. When several paths are
equally short, this order decides which one is returned. The length is always
the shortest, which `test_bfs` checks, and the same input always gives the same
path. That makes tests and sample outputs stable.

One effect is cosmetic only. Among equal paths, the chosen one can turn more
often than needed, a staircase rather than one L-shaped bend. In a game this
can look less natural. Preferring the current direction on ties would fix it
if it ever matters. It is not a correctness problem.

## R1: needs a UTF-8 terminal

The map is drawn with `·`, `██` and box-drawing lines. A terminal that is not
set to UTF-8 shows garbled characters. `NO_COLOR=1` removes the colour but not
these characters. The README says so under "Build and run".

## P1: does not build with MSVC on Windows

`main.cpp` uses `isatty()` from `<unistd.h>` to decide whether to print colour.
That header is POSIX: Linux and macOS have it, MSVC does not. Only the program
is affected. `pathfinder::core` and `pathfinder::io` use standard C++ only.

A fix would use `_isatty` and `_fileno` from `<io.h>` under `#ifdef _WIN32`.
