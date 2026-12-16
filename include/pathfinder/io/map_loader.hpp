// map_loader.hpp
// IO layer. Reads a RiskyLab Tilemap Editor JSON file into a core::Grid plus
// the start and target positions marked in it. JSON never appears in this
// header, so callers do not depend on the JSON library.
#pragma once

#include <iosfwd>
#include <optional>
#include <stdexcept>
#include <string>

#include "pathfinder/core/grid.hpp"
#include "pathfinder/core/position.hpp"

namespace pathfinder::io {

/// Tile codes used by the RiskyLab map files (see ASSUMPTIONS.md).
namespace tile_code {
inline constexpr double kGround = -1.0;     // walkable
inline constexpr double kElevated = 3.0;    // wall
inline constexpr double kUnknownZero = 0.0; // wall, assumption A2
inline constexpr double kStartA = 8.1;      // start, as in the example file
inline constexpr double kStartB = 8.3;      // start, as in the PDF
inline constexpr double kTarget = 0.5;      // target
}  // namespace tile_code

/// Smallest map the loader accepts, from the PDF: "at least 32x32" (D14).
inline constexpr int kMinMapSize = 32;

/// Thrown when a map file cannot be used. The message says why and, where it
/// applies, at which (x, y) position.
class MapError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// A loaded map. start and target are empty if the file does not mark them,
/// so the caller can supply them instead (command-line overrides).
struct Map {
    core::Grid grid;
    std::optional<core::Position> start;
    std::optional<core::Position> target;
};

/// Parses a map from a stream. Throws MapError on any problem.
Map load_map(std::istream& in);

/// Opens and parses a map file. Throws MapError if the file cannot be opened
/// or is not a valid map.
Map load_map_file(const std::string& path);

}  // namespace pathfinder::io
