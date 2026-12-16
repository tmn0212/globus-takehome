// main.cpp
// App layer. TEMPORARY entry point: loads a map, runs BFS from the start tile
// to the target tile, and prints the path. The full command line from D7
// (--start, --target, --random, --seed) and the exit codes from D8 come next.
#include <iostream>

#include "pathfinder/core/bfs.hpp"
#include "pathfinder/io/map_loader.hpp"
#include "pathfinder/io/render.hpp"

// Usage: pathfinder <map.json>
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <map.json>\n";
        return 1;
    }
    try {
        const auto map = pathfinder::io::load_map_file(argv[1]);
        if (!map.start || !map.target) {
            std::cerr << "error: map has no start or no target tile\n";
            return 1;
        }
        const auto path = pathfinder::core::find_path(map.grid, *map.start, *map.target);
        if (!path) {
            std::cout << pathfinder::io::render_ascii(map.grid, nullptr, map.start, map.target);
            std::cerr << "no path from start to target\n";
            return 2;
        }
        std::cout << pathfinder::io::render_ascii(map.grid, &*path, map.start, map.target);
        std::cout << "steps: " << path->size() - 1 << '\n';
        for (const auto& p : *path) std::cout << '(' << p.x << ',' << p.y << ") ";
        std::cout << '\n';
    } catch (const pathfinder::io::MapError& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
