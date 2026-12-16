#!/usr/bin/env python3
"""make_samples.py

Generates the sample maps in samples/ in RiskyLab Tilemap Editor JSON format.
Each map is drawn below as ASCII art and converted to tile codes:

    .  ground (-1)     #  elevated (3)     S  start (8.3)     T  target (0.5)

Run from the repo root:  python3 tools/make_samples.py
The output files are committed, so you only need to run this after editing.
"""
import json
import os
import sys

CODES = {".": -1, "#": 3, "S": 8.3, "T": 0.5}
TILE_PX = 32


def to_riskylab(rows, extra_codes=None):
    """Turns rows of ASCII art into a RiskyLab JSON document."""
    codes = dict(CODES, **(extra_codes or {}))
    w, h = len(rows[0]), len(rows)
    assert all(len(r) == w for r in rows), "rows must be the same length"
    data = [codes[c] for row in rows for c in row]
    return {
        "layers": [{"name": "world", "tileset": "MapEditor Tileset_woodland.png", "data": data}],
        "tilesets": [{"name": "MapEditor Tileset_woodland.png",
                      "image": "MapEditor Tileset_woodland.png",
                      "imagewidth": 512, "imageheight": 512,
                      "tilewidth": TILE_PX, "tileheight": TILE_PX}],
        "canvas": {"width": w * TILE_PX, "height": h * TILE_PX},
    }


def blank(w=32, h=32):
    """An all-ground map as a list of mutable rows."""
    return [["."] * w for _ in range(h)]


def put(grid, x, y, ch):
    grid[y][x] = ch


def rows_of(grid):
    return ["".join(r) for r in grid]


def open_field():
    """No walls. Start top-left, target bottom-right: 31 + 31 = 62 steps."""
    g = blank()
    put(g, 0, 0, "S"); put(g, 31, 31, "T")
    return rows_of(g)


def adjacent():
    """Target right next to the start: 1 step."""
    g = blank()
    put(g, 10, 10, "S"); put(g, 11, 10, "T")
    return rows_of(g)


def serpentine():
    """Horizontal walls with alternating gaps force a zig-zag route."""
    g = blank()
    for y in range(2, 32, 4):
        gap = 31 if (y // 4) % 2 == 0 else 0
        for x in range(32):
            if x != gap:
                put(g, x, y, "#")
    put(g, 0, 0, "S"); put(g, 0, 31, "T")
    return rows_of(g)


def walled_off():
    """Target sealed inside a ring of walls: no path (exit 2)."""
    g = blank()
    for i in range(12, 19):
        put(g, i, 12, "#"); put(g, i, 18, "#"); put(g, 12, i, "#"); put(g, 18, i, "#")
    put(g, 2, 2, "S"); put(g, 15, 15, "T")
    return rows_of(g)


def wide_40x32():
    """Non-square map (E12): 40 columns, 32 rows, a wall with one gap."""
    g = blank(40, 32)
    for y in range(32):
        if y != 16:
            put(g, 20, y, "#")
    put(g, 0, 0, "S"); put(g, 39, 0, "T")
    return rows_of(g)


def zero_tile_blocks():
    """Shows assumption A2: tile 0 is a wall. A wall at x=16 has two gaps. The
    near gap (y=5) is plugged with a 0 tile, so the unit must use the far gap
    (y=25): 71 steps. If 0 were ground the answer would be 31."""
    g = blank()
    for y in range(32):
        if y not in (5, 25):
            put(g, 16, y, "#")
    put(g, 16, 5, "0")
    put(g, 0, 5, "S"); put(g, 31, 5, "T")
    return rows_of(g)


def main():
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "samples")
    good = {
        "open_field.json": open_field(),
        "adjacent.json": adjacent(),
        "serpentine.json": serpentine(),
        "walled_off.json": walled_off(),
        "wide_40x32.json": wide_40x32(),
    }
    docs = {name: to_riskylab(rows) for name, rows in good.items()}
    g = [["#"] * 32 for _ in range(32)]; put(g, 4, 4, ".")
    docs["one_ground_tile.json"] = to_riskylab(rows_of(g))  # E22 with --random
    docs["zero_tile_blocks.json"] = to_riskylab(zero_tile_blocks(), {"0": 0})

    # Broken maps: each must be rejected with exit code 1.
    g = blank(); put(g, 0, 0, "S"); put(g, 5, 5, "T"); put(g, 3, 1, "?")
    docs["bad_unknown_value.json"] = to_riskylab(rows_of(g), {"?": 7})
    g = blank(); put(g, 0, 0, "S"); put(g, 1, 0, "S"); put(g, 5, 5, "T")
    docs["bad_two_starts.json"] = to_riskylab(rows_of(g))
    g = blank(16, 16); put(g, 0, 0, "S"); put(g, 15, 15, "T")
    docs["bad_too_small_16x16.json"] = to_riskylab(rows_of(g))
    g = blank(); put(g, 0, 0, "S")
    docs["bad_no_target.json"] = to_riskylab(rows_of(g))
    g = blank(); put(g, 0, 0, "S"); put(g, 5, 5, "T")
    doc = to_riskylab(rows_of(g)); doc["layers"][0]["data"].pop()
    docs["bad_size_mismatch.json"] = doc

    for name, doc in docs.items():
        with open(os.path.join(out, name), "w") as f:
            json.dump(doc, f)
    with open(os.path.join(out, "bad_not_json.json"), "w") as f:
        f.write('{"layers": [ this is not json\n')
    print(f"wrote {len(docs) + 1} files to {os.path.normpath(out)}", file=sys.stderr)


if __name__ == "__main__":
    main()
