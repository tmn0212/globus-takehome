// test_render.cpp
// Unit tests for pathfinder::io::render_map and describe_moves: compares the
// full text output for small maps. Plain asserts; NDEBUG is undefined so they
// always run.
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <string>

#include "../core/ascii_grid.hpp"
#include "pathfinder/io/render.hpp"

using namespace pathfinder;

// The path is drawn as one joined line from S to T; walls and ground keep
// their own symbols. Each tile is two characters wide.
static void test_draws_path_as_a_line() {
    const core::Grid g = ascii_grid({"..#",
                                     "..."});
    const core::Path path{{0, 0}, {0, 1}, {1, 1}, {2, 1}};
    const std::string expected =
        "    0 1 2\n"
        "  0 S · ██\n"
        "  1 └───T \n";
    assert(io::render_map(g, &path, core::Position{0, 0}, core::Position{2, 1}, false) == expected);
}

// Without a path, only the terrain is drawn.
static void test_map_only() {
    const core::Grid g = ascii_grid({".#"});
    assert(io::render_map(g, nullptr, std::nullopt, std::nullopt, false) == "    0 1\n  0 · ██\n");
}

// Colour adds ANSI escape codes; no colour means none at all.
static void test_color_switch() {
    const core::Grid g = ascii_grid({".#"});
    assert(io::render_map(g, nullptr, std::nullopt, std::nullopt, true).find("\033[") != std::string::npos);
    assert(io::render_map(g, nullptr, std::nullopt, std::nullopt, false).find("\033[") == std::string::npos);
}

// Consecutive steps in one direction are grouped.
static void test_describe_moves() {
    const core::Path path{{0, 0}, {1, 0}, {2, 0}, {2, 1}, {1, 1}, {1, 0}};
    assert(io::describe_moves(path) == "→2 ↓1 ←1 ↑1");
    assert(io::describe_moves(core::Path{{3, 3}}).empty());
}

int main() {
    test_draws_path_as_a_line();
    test_map_only();
    test_color_switch();
    test_describe_moves();
    std::cout << "test_render: all passed\n";
    return 0;
}
