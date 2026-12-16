// grid.cpp
// Core layer. Implementation of Grid: validates its size on construction and
// answers bounds and walkability questions.
#include "pathfinder/core/grid.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace pathfinder::core {

// Stores the tiles. Throws if the size is not positive or the tile count is wrong.
Grid::Grid(int width, int height, std::vector<Tile> tiles)
    : width_(width), height_(height), tiles_(std::move(tiles)) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("grid size must be positive, got " + std::to_string(width) +
                                    "x" + std::to_string(height));
    }
    const auto expected = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    if (tiles_.size() != expected) {
        throw std::invalid_argument("grid " + std::to_string(width) + "x" +
                                    std::to_string(height) + " needs " +
                                    std::to_string(expected) + " tiles, got " +
                                    std::to_string(tiles_.size()));
    }
}

// True if p lies inside the map.
bool Grid::in_bounds(Position p) const {
    return p.x >= 0 && p.y >= 0 && p.x < width_ && p.y < height_;
}

// True if p lies inside the map and is Ground. Checking bounds first keeps
// index() from being called with an invalid position.
bool Grid::is_walkable(Position p) const {
    return in_bounds(p) && tiles_[index(p)] == Tile::Ground;
}

// Row-major index: row y starts at y * width. size_t avoids int overflow on large maps.
std::size_t Grid::index(Position p) const {
    return static_cast<std::size_t>(p.y) * static_cast<std::size_t>(width_) +
           static_cast<std::size_t>(p.x);
}

}  // namespace pathfinder::core
