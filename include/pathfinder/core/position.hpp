// position.hpp
// Core layer. The Position type: one tile on the map, given as (x, y).
#pragma once

namespace pathfinder::core {

/// A tile on the map. x is the column, y is the row, (0, 0) is the top-left.
struct Position {
    int x = 0;
    int y = 0;

    friend bool operator==(const Position&, const Position&) = default;
};

}  // namespace pathfinder::core
