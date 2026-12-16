// ascii_grid.hpp
// Test helper: build a Grid from rows of text. '#' is a wall, anything else
// is ground. All rows must be the same length.

#pragma once

#include <string>
#include <vector>

#include "pathfinder/core/grid.hpp"

// Converts rows of text into a Grid, row by row.
inline pathfinder::core::Grid ascii_grid(const std::vector<std::string>& rows) {
    using pathfinder::core::Tile;
    std::vector<Tile> tiles;
    for (const auto& row : rows)
        for (char c : row) tiles.push_back(c == '#' ? Tile::Wall : Tile::Ground);
    const int width = rows.empty() ? 0 : static_cast<int>(rows[0].size());
    return {width, static_cast<int>(rows.size()), std::move(tiles)};
}
