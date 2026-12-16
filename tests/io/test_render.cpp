// test_render.cpp
// Unit tests for pathfinder::io::render_ascii: compares the full text output
// for a small map. Plain asserts; NDEBUG is undefined so they always run.
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <string>

#include "../core/ascii_grid.hpp"
#include "pathfinder/io/render.hpp"

using namespace pathfinder;

// Walls, path, start and target each get their own symbol, with rulers.
static void test_draws_path_start_and_target() {
    const core::Grid g = ascii_grid({"..#",
                                     "..."});
    const core::Path path{{0, 0}, {0, 1}, {1, 1}, {2, 1}};
    const std::string expected =
        "    012\n"
        "  0 S.#\n"
        "  1 **T\n";
    assert(io::render_ascii(g, &path, core::Position{0, 0}, core::Position{2, 1}) == expected);
}

// Without a path, only the terrain is drawn.
static void test_map_only() {
    const core::Grid g = ascii_grid({".#"});
    assert(io::render_ascii(g) == "    01\n  0 .#\n");
}

int main() {
    test_draws_path_start_and_target();
    test_map_only();
    std::cout << "test_render: all passed\n";
    return 0;
}
