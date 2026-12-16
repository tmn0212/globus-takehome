// render.hpp
// IO layer. Draws a map, and optionally a path on it, as text for the
// terminal so a run can be checked by eye. Colour is optional so the same
// output can go to a file or a test without escape codes.
#pragma once

#include <optional>
#include <string>

#include "pathfinder/core/bfs.hpp"
#include "pathfinder/core/grid.hpp"
#include "pathfinder/core/position.hpp"

namespace pathfinder::io {

/// Returns the map as text, one line per row, with x and y rulers. Each tile
/// is two characters wide so the map looks roughly square in a terminal.
///   ·  ground   ██ wall   S start   T target
///   ─ │ ┌ ┐ └ ┘  the path, drawn as a continuous line
/// If color is true, ANSI colour codes are added.
std::string render_map(const core::Grid& grid, const core::Path* path,
                       std::optional<core::Position> start,
                       std::optional<core::Position> target, bool color);

/// Summarises a path as runs of moves, e.g. "→19 ↓16 →19 ↑16".
/// Returns an empty string for a path with fewer than two positions.
std::string describe_moves(const core::Path& path);

}  // namespace pathfinder::io
