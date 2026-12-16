// render.cpp
// IO layer. Text drawing of a map and path. The x ruler shows the last digit
// of each column; the y ruler shows the full row number.
#include "pathfinder/io/render.hpp"

#include <cstdio>
#include <vector>

namespace pathfinder::io {

// Builds a character canvas from the grid, paints the path, then the start
// and target on top, and joins it into lines with rulers.
std::string render_ascii(const core::Grid& grid, const core::Path* path,
                         std::optional<core::Position> start,
                         std::optional<core::Position> target) {
    std::vector<char> cells(grid.size());
    for (int y = 0; y < grid.height(); ++y)
        for (int x = 0; x < grid.width(); ++x)
            cells[grid.index({x, y})] = grid.is_walkable({x, y}) ? '.' : '#';

    if (path)
        for (const auto& p : *path)
            if (grid.in_bounds(p)) cells[grid.index(p)] = '*';
    if (start && grid.in_bounds(*start)) cells[grid.index(*start)] = 'S';
    if (target && grid.in_bounds(*target)) cells[grid.index(*target)] = 'T';

    std::string out = "    ";
    for (int x = 0; x < grid.width(); ++x) out += static_cast<char>('0' + x % 10);
    out += '\n';
    for (int y = 0; y < grid.height(); ++y) {
        char label[16];
        std::snprintf(label, sizeof label, "%3d ", y);
        out += label;
        for (int x = 0; x < grid.width(); ++x) out += cells[grid.index({x, y})];
        out += '\n';
    }
    return out;
}

}  // namespace pathfinder::io
