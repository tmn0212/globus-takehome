// main.cpp
// App layer. TEMPORARY entry point: loads a map, runs BFS from the start tile
// to the target tile, draws the map with the path, and prints the result.
// The full command line from D7 (--start, --target, --random, --seed) comes
// next. Exit codes follow D8: 0 path found, 1 bad input, 2 no path.
#include <cstdlib>
#include <iostream>
#include <string>

#include <unistd.h>

#include "pathfinder/core/bfs.hpp"
#include "pathfinder/io/map_loader.hpp"
#include "pathfinder/io/render.hpp"

namespace {

constexpr int kExitPathFound = 0;
constexpr int kExitBadInput = 1;
constexpr int kExitNoPath = 2;

// Colour only when writing to a terminal and NO_COLOR is not set
// (https://no-color.org), so piped or redirected output stays plain.
bool use_color(int fd) {
    return isatty(fd) && std::getenv("NO_COLOR") == nullptr;
}

// Wraps text in an ANSI colour when enabled.
std::string paint(const std::string& text, const char* code, bool color) {
    return color ? std::string(code) + text + "\033[0m" : text;
}

constexpr const char* kGreen = "\033[1;32m";
constexpr const char* kRed = "\033[1;31m";

// Prints an error on stderr in red and returns the exit code to use.
int fail(const std::string& what, const std::string& detail, int code) {
    std::cerr << paint(what, kRed, use_color(STDERR_FILENO)) << ": " << detail << '\n';
    return code;
}

}  // namespace

// Usage: pathfinder <map.json>
int main(int argc, char* argv[]) {
    if (argc < 2) return fail("usage", std::string(argv[0]) + " <map.json>", kExitBadInput);

    const bool color = use_color(STDOUT_FILENO);
    try {
        const auto map = pathfinder::io::load_map_file(argv[1]);
        if (!map.start || !map.target)
            return fail("map error", "map has no start or no target tile", kExitBadInput);

        const auto path = pathfinder::core::find_path(map.grid, *map.start, *map.target);
        std::cout << pathfinder::io::render_map(map.grid, path ? &*path : nullptr, map.start,
                                                map.target, color);
        if (!path) {
            return fail("no path",
                        "the map is valid, but the target cannot be reached from the start",
                        kExitNoPath);
        }

        std::cout << paint("path found: " + std::to_string(path->size() - 1) + (path->size() == 2 ? " step" : " steps"), kGreen, color)
                  << '\n';
        std::cout << "moves: " << pathfinder::io::describe_moves(*path) << '\n';
        std::cout << "positions:";
        for (const auto& p : *path) std::cout << " (" << p.x << ',' << p.y << ')';
        std::cout << '\n';
        return kExitPathFound;
    } catch (const pathfinder::io::MapError& e) {
        return fail("map error", e.what(), kExitBadInput);
    }
}
