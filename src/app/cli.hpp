// cli.hpp
// App layer. Command-line options (D7): parsing the arguments, checking
// user-given positions against the map, and picking random positions.
// Kept apart from main.cpp so every rule here has a unit test.
#pragma once

#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "pathfinder/core/grid.hpp"
#include "pathfinder/core/position.hpp"

namespace pathfinder::app {

/// A wrong command line or an unusable position. main reports it with exit
/// code 1, like a broken map.
class InputError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// What the user asked for on the command line.
struct Options {
    std::string map_path;
    std::optional<core::Position> start;   // --start x,y
    std::optional<core::Position> target;  // --target x,y
    bool random = false;                   // --random
    std::optional<std::uint32_t> seed;     // --seed N (only with --random)
    bool help = false;                     // --help or -h
};

/// The usage text printed by --help and after a usage error.
std::string usage(const std::string& program);

/// Parses the arguments after the program name. Throws InputError for an
/// unknown flag, a missing or malformed value, --random combined with
/// --start/--target, --seed without --random, or not exactly one map path.
Options parse_args(const std::vector<std::string>& args);

/// Parses "x,y" (whole numbers, no spaces). Throws InputError otherwise.
core::Position parse_position(const std::string& text);

/// Throws InputError if p is outside the grid (E6) or on a wall (E5).
/// `what` names the position in the message, e.g. "start".
void check_endpoint(const core::Grid& grid, core::Position p, const std::string& what);

/// Picks two different ground tiles, start then target, using the given seed.
/// The same seed and map always give the same pair. Throws InputError if the
/// map has fewer than two ground tiles (E22).
std::pair<core::Position, core::Position> pick_random_endpoints(const core::Grid& grid,
                                                                std::uint32_t seed);

}  // namespace pathfinder::app
