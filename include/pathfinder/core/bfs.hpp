// bfs.hpp
// Core layer. Single-unit shortest-path search (breadth-first search) on a Grid.
#pragma once

#include <optional>
#include <vector>

#include "pathfinder/core/grid.hpp"
#include "pathfinder/core/position.hpp"

namespace pathfinder::core {

/// Ordered positions from start to goal, both included.
using Path = std::vector<Position>;

/// Shortest 4-way path from start to goal using breadth-first search.
///
/// Returns std::nullopt if no path exists, or if start or goal is outside
/// the grid or not walkable. If start == goal, returns {start}.
/// Neighbours are tried in the order up, right, down, left, so the same
/// input always gives the same path. Time and memory are O(width * height).
std::optional<Path> find_path(const Grid& grid, Position start, Position goal);

}  // namespace pathfinder::core
