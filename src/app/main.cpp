// main.cpp
// App layer. The pathfinder command-line program:
//   1. read the options (cli.hpp, D7),
//   2. load the map (io),
//   3. decide start and target: from the map, from --start/--target, or --random,
//   4. run BFS (core), draw the map with the path, print the result.
// Exit codes follow D8: 0 path found, 1 bad input, 2 no path.
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include <unistd.h>

#include "cli.hpp"
#include "pathfinder/core/bfs.hpp"
#include "pathfinder/io/map_loader.hpp"
#include "pathfinder/io/render.hpp"

namespace {

using namespace pathfinder;

constexpr int kExitPathFound = 0;
constexpr int kExitBadInput = 1;
constexpr int kExitNoPath = 2;

constexpr const char* kGreen = "\033[1;32m";
constexpr const char* kRed = "\033[1;31m";

// Colour only when writing to a terminal and NO_COLOR is not set
// (https://no-color.org), so piped or redirected output stays plain.
bool use_color(int fd) {
    return isatty(fd) && std::getenv("NO_COLOR") == nullptr;
}

// Wraps text in an ANSI colour when enabled.
std::string paint(const std::string& text, const char* code, bool color) {
    return color ? std::string(code) + text + "\033[0m" : text;
}

// Prints "<what>: <detail>" on stderr, the label in red, and returns code.
int fail(const std::string& what, const std::string& detail, int code) {
    std::cerr << paint(what, kRed, use_color(STDERR_FILENO)) << ": " << detail << '\n';
    return code;
}

// Works out the start and target for this run (step 3 above). Command-line
// values win over the map's tiles. Throws app::InputError if a position is
// missing, off the map or on a wall.
std::pair<core::Position, core::Position> choose_endpoints(const app::Options& opt,
                                                           const io::Map& map) {
    if (opt.random) {
        const std::uint32_t seed = opt.seed ? *opt.seed : std::random_device{}();
        const auto picked = app::pick_random_endpoints(map.grid, seed);
        std::cout << "random positions, seed " << seed << " (repeat with --random --seed "
                  << seed << ")\n";
        return picked;
    }
    const auto start = opt.start ? opt.start : map.start;
    const auto target = opt.target ? opt.target : map.target;
    if (!start) throw app::InputError("map has no start tile (8.1 or 8.3); pass --start x,y");
    if (!target) throw app::InputError("map has no target tile (0.5); pass --target x,y");
    app::check_endpoint(map.grid, *start, "start");
    app::check_endpoint(map.grid, *target, "target");
    return {*start, *target};
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string program = argc > 0 ? argv[0] : "pathfinder";
    app::Options opt;
    try {
        opt = app::parse_args(std::vector<std::string>(argv + 1, argv + argc));
    } catch (const app::InputError& e) {
        std::cerr << app::usage(program);
        return fail("usage error", e.what(), kExitBadInput);
    }
    if (opt.help) {
        std::cout << app::usage(program);
        return kExitPathFound;
    }

    const bool color = use_color(STDOUT_FILENO);
    try {
        const io::Map map = io::load_map_file(opt.map_path);
        const auto [start, target] = choose_endpoints(opt, map);

        const auto path = core::find_path(map.grid, start, target);
        std::cout << io::render_map(map.grid, path ? &*path : nullptr, start, target, color);
        if (!path) {
            return fail("no path",
                        "the map is valid, but the target cannot be reached from the start",
                        kExitNoPath);
        }

        const std::size_t steps = path->size() - 1;
        std::cout << paint("path found: " + std::to_string(steps) + (steps == 1 ? " step" : " steps"),
                           kGreen, color)
                  << '\n';
        if (steps > 0) std::cout << "moves: " << io::describe_moves(*path) << '\n';
        std::cout << "positions:";
        for (const auto& p : *path) std::cout << " (" << p.x << ',' << p.y << ')';
        std::cout << '\n';
        return kExitPathFound;
    } catch (const io::MapError& e) {
        return fail("map error", e.what(), kExitBadInput);
    } catch (const app::InputError& e) {
        return fail("input error", e.what(), kExitBadInput);
    }
}
