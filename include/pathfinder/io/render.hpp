// render.hpp
// IO layer. Draws a map, and optionally a path on it, as text for the
// terminal, so a run can be checked by eye.
#pragma once

#include <optional>
#include <string>

#include "pathfinder/core/bfs.hpp"
#include "pathfinder/core/grid.hpp"
#include "pathfinder/core/position.hpp"

namespace pathfinder::io {

/// Returns the map as text, one line per row, with x and y rulers.
///   .  ground     #  wall     *  path     S  start     T  target
/// start and target are drawn when given; path tiles are drawn under them.
std::string render_ascii(const core::Grid& grid, const core::Path* path = nullptr,
                         std::optional<core::Position> start = std::nullopt,
                         std::optional<core::Position> target = std::nullopt);

}  // namespace pathfinder::io
