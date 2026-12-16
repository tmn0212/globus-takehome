// grid.hpp
// Core layer. Grid: the battlefield as a rectangle of Ground and Wall tiles.
// It knows nothing about files or JSON. The io layer builds it.
#pragma once

#include <cstddef>
#include <vector>

#include "pathfinder/core/position.hpp"

namespace pathfinder::core {

/// What a unit can do on a tile. Start and target tiles are Ground.
enum class Tile { Ground, Wall };

/// A rectangular map of tiles, stored row by row (index = y * width + x).
class Grid {
public:
    /// Throws std::invalid_argument if width or height is not positive, or
    /// if tiles.size() != width * height.
    Grid(int width, int height, std::vector<Tile> tiles);

    /// Number of columns (tiles along x).
    int width() const { return width_; }
    /// Number of rows (tiles along y).
    int height() const { return height_; }

    /// True if p is inside the map: 0 <= x < width and 0 <= y < height.
    bool in_bounds(Position p) const;

    /// True if p is inside the map and is Ground.
    bool is_walkable(Position p) const;

    /// Row-major index of p. Precondition: in_bounds(p).
    std::size_t index(Position p) const;

    /// Total number of tiles, width * height.
    std::size_t size() const { return tiles_.size(); }

private:
    int width_;
    int height_;
    std::vector<Tile> tiles_;
};

}  // namespace pathfinder::core
