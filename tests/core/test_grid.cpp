// test_grid.cpp
// Unit tests for pathfinder::core::Grid. Plain asserts; NDEBUG is undefined
// so they also run in Release builds.
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <stdexcept>

#include "ascii_grid.hpp"

using namespace pathfinder::core;

// Index runs left to right, then top to bottom.
static void test_size_and_index_are_row_major() {
    const Grid g = ascii_grid({"...",
                               "..."});
    assert(g.width() == 3 && g.height() == 2 && g.size() == 6);
    assert(g.index({0, 0}) == 0);
    assert(g.index({2, 0}) == 2);
    assert(g.index({0, 1}) == 3);  // next row starts at width
    assert(g.index({2, 1}) == 5);
}

// One past each edge is outside; the corners are inside.
static void test_in_bounds_edges() {
    const Grid g = ascii_grid({"...",
                               "..."});
    assert(g.in_bounds({0, 0}) && g.in_bounds({2, 1}));
    assert(!g.in_bounds({-1, 0}) && !g.in_bounds({0, -1}));
    assert(!g.in_bounds({3, 0}) && !g.in_bounds({0, 2}));
}

// Only in-bounds Ground tiles can be walked on.
static void test_walls_and_outside_are_not_walkable() {
    const Grid g = ascii_grid({".#"});
    assert(g.is_walkable({0, 0}));
    assert(!g.is_walkable({1, 0}));   // wall
    assert(!g.is_walkable({2, 0}));   // outside
}

// Width and height are independent.
static void test_non_square_grid() {  // E12
    const Grid g = ascii_grid({"....",
                               "....",
                               "...."});
    assert(g.width() == 4 && g.height() == 3);
    assert(g.in_bounds({3, 2}) && !g.in_bounds({2, 3}));
}

// A tile count that does not match width * height, or a zero size, throws.
static void test_rejects_bad_sizes() {  // E8
    bool threw = false;
    try { Grid(2, 2, std::vector<Tile>(3, Tile::Ground)); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    threw = false;
    try { Grid(0, 1, {}); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
}

int main() {
    test_size_and_index_are_row_major();
    test_in_bounds_edges();
    test_walls_and_outside_are_not_walkable();
    test_non_square_grid();
    test_rejects_bad_sizes();
    std::cout << "test_grid: all passed\n";
    return 0;
}
