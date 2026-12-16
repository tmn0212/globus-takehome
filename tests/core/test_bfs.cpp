// test_bfs.cpp
// Unit tests for pathfinder::core::find_path (BFS). Plain asserts; NDEBUG is
// undefined so they also run in Release builds.
#undef NDEBUG
#include <cassert>
#include <cstdlib>
#include <iostream>

#include "ascii_grid.hpp"
#include "pathfinder/core/bfs.hpp"

using namespace pathfinder::core;

// Every step in the path moves exactly one tile up, down, left or right,
// onto a walkable tile.
static bool is_valid_4way_path(const Grid& g, const Path& p) {
    for (std::size_t i = 0; i < p.size(); ++i) {
        if (!g.is_walkable(p[i])) return false;
        if (i > 0 && std::abs(p[i].x - p[i - 1].x) + std::abs(p[i].y - p[i - 1].y) != 1)
            return false;
    }
    return true;
}

// Exact expected path, checked by hand before the code was written.
static void test_worked_example_from_design_notes() {
    // Same 4x3 map as the hand-traced example in AI_LOG.md, entry 8.
    const Grid g = ascii_grid({"..#.",
                               ".#..",
                               "...."});
    const auto path = find_path(g, {0, 0}, {3, 2});
    assert(path.has_value());
    const Path expected{{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}, {3, 2}};
    assert(*path == expected);
}

// With no walls, the shortest path length is |dx| + |dy| steps.
static void test_open_grid_length_is_manhattan_distance() {
    const Grid g = ascii_grid({".....",
                               ".....",
                               "....."});
    const auto path = find_path(g, {0, 0}, {4, 2});
    assert(path && path->size() == 4 + 2 + 1);  // steps + 1, start included
    assert((path->front() == Position{0, 0} && path->back() == Position{4, 2}));
    assert(is_valid_4way_path(g, *path));
}

// A wall in the straight line forces a longer but still shortest detour.
static void test_detour_around_wall() {
    const Grid g = ascii_grid({"...",
                               ".#.",
                               "..."});
    const auto path = find_path(g, {1, 0}, {1, 2});
    assert(path && path->size() == 5);  // around the wall: 4 steps
    assert(is_valid_4way_path(g, *path));
}

// A full wall between start and goal means no path.
static void test_no_path_returns_nullopt() {  // E1
    const Grid g = ascii_grid({".#.",
                               ".#.",
                               ".#."});
    assert(!find_path(g, {0, 0}, {2, 2}).has_value());
}

// Zero steps: the path is just the start.
static void test_start_equals_goal() {  // E2
    const Grid g = ascii_grid({"..", ".."});
    const auto path = find_path(g, {1, 1}, {1, 1});
    assert((path && *path == Path{{1, 1}}));
}

// One step: the path is start then goal.
static void test_adjacent_goal() {  // E16
    const Grid g = ascii_grid({".."});
    const auto path = find_path(g, {0, 0}, {1, 0});
    assert(path && (*path == Path{{0, 0}, {1, 0}}));
}

// Endpoints that are walls or off the map are rejected, not searched.
static void test_wall_or_outside_endpoints_return_nullopt() {  // E5, E6
    const Grid g = ascii_grid({".#"});
    assert(!find_path(g, {0, 0}, {1, 0}));    // goal on wall
    assert(!find_path(g, {1, 0}, {0, 0}));    // start on wall
    assert(!find_path(g, {0, 0}, {5, 0}));    // goal outside
    assert(!find_path(g, {-1, 0}, {0, 0}));   // start outside
}

// The fixed neighbour order makes the result repeatable.
static void test_same_input_same_path() {  // E17
    const Grid g = ascii_grid({"....",
                               "....",
                               "...."});
    assert(find_path(g, {0, 0}, {3, 2}) == find_path(g, {0, 0}, {3, 2}));
}

int main() {
    test_worked_example_from_design_notes();
    test_open_grid_length_is_manhattan_distance();
    test_detour_around_wall();
    test_no_path_returns_nullopt();
    test_start_equals_goal();
    test_adjacent_goal();
    test_wall_or_outside_endpoints_return_nullopt();
    test_same_input_same_path();
    std::cout << "test_bfs: all passed\n";
    return 0;
}
