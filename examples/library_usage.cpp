// library_usage.cpp
// Template for using the pathfinder as a library. Every use follows the same
// three steps:
//
//   1. Get a core::Grid    -> from a map file (io::load_map_file)
//                             or from your own data (core::Grid constructor)
//   2. Search              -> core::find_path(grid, start, goal)
//   3. Use the result      -> std::optional<core::Path>: empty means no path
//
// Link pathfinder::io for step 1 from a file, or only pathfinder::core if you
// build the grid yourself. CTest builds and runs this file, so it stays correct.
#include <iostream>
#include <optional>

#include "pathfinder/core/bfs.hpp"         // step 2: find_path, Path
#include "pathfinder/core/grid.hpp"        // step 1b: Grid, Tile
#include "pathfinder/io/map_loader.hpp"    // step 1a: load_map_file, Map, MapError

using namespace pathfinder;

// Step 3, shared by both examples: what a caller typically does with a result.
static void use_result(const std::optional<core::Path>& path) {
    if (!path) {
        std::cout << "  no path\n";
        return;
    }
    if (path->size() == 1) {  // start == goal: nothing to do
        std::cout << "  already at the goal\n";
        return;
    }
    // (*path)[0] is the start; (*path)[1] is the first tile to move to.
    std::cout << "  " << path->size() - 1 << " steps, first move to (" << (*path)[1].x << ','
              << (*path)[1].y << ")\n";
}

// Example A: the grid comes from a RiskyLab map file.
static int example_from_file(const char* file) {
    std::cout << "A. from file " << file << '\n';
    try {
        const io::Map map = io::load_map_file(file);                       // step 1a
        if (!map.start || !map.target) return 1;  // the file may not mark them
        use_result(core::find_path(map.grid, *map.start, *map.target));  // steps 2, 3
        return 0;
    } catch (const io::MapError& e) {  // every map problem is a MapError
        std::cerr << "  map error: " << e.what() << '\n';
        return 1;
    }
}

// Example B: the grid comes from your own terrain data, no file, no JSON.
static int example_from_memory() {
    std::cout << "B. from memory\n";
    const core::Tile G = core::Tile::Ground, W = core::Tile::Wall;
    const core::Grid grid(3, 3, {G, G, W,     // row y=0
                                 G, W, G,     // row y=1
                                 G, G, G});   // row y=2          // step 1b
    use_result(core::find_path(grid, {0, 0}, {2, 1}));            // steps 2, 3
    return 0;
}

int main() {
    if (example_from_file(EXAMPLE_MAP) != 0) return 1;
    return example_from_memory();
}
