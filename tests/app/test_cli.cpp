// test_cli.cpp
// Unit tests for the command-line rules in src/app/cli.hpp (D7): argument
// parsing, position checks (E5, E6) and random picking (E22).
// Plain asserts; NDEBUG is undefined so they always run.
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "../core/ascii_grid.hpp"
#include "cli.hpp"

using namespace pathfinder;
using app::InputError;

// True if parse_args throws InputError with `expected` in its message.
static bool rejects(const std::vector<std::string>& args, const std::string& expected) {
    try { app::parse_args(args); } catch (const InputError& e) {
        return std::string(e.what()).find(expected) != std::string::npos;
    }
    return false;
}

// Valid command lines give the expected options.
static void test_parse_valid() {
    auto o = app::parse_args({"map.json"});
    assert(o.map_path == "map.json" && !o.start && !o.target && !o.random);

    o = app::parse_args({"--start", "1,2", "map.json", "--target", "30,8"});
    assert((o.start == core::Position{1, 2} && o.target == core::Position{30, 8}));

    o = app::parse_args({"map.json", "--random", "--seed", "42"});
    assert(o.random && o.seed == 42u);

    assert(app::parse_args({"--help"}).help);
}

// Every malformed command line is rejected with a clear reason.
static void test_parse_invalid() {
    assert(rejects({}, "exactly one map file"));
    assert(rejects({"a.json", "b.json"}, "exactly one map file"));
    assert(rejects({"map.json", "--bogus"}, "unknown option '--bogus'"));
    assert(rejects({"map.json", "--start"}, "--start needs a value"));
    assert(rejects({"map.json", "--start", "1;2"}, "position must be x,y"));
    assert(rejects({"map.json", "--start", "1,two"}, "position must be x,y"));
    assert(rejects({"map.json", "--random", "--start", "1,2"}, "do not combine"));
    assert(rejects({"map.json", "--seed", "5"}, "only makes sense with --random"));
    assert(rejects({"map.json", "--random", "--seed", "-1"}, "--seed must be"));
}

// Positions parse as whole numbers; negatives parse (and are later off-map).
static void test_parse_position() {
    assert((app::parse_position("0,25") == core::Position{0, 25}));
    assert((app::parse_position("-1,3") == core::Position{-1, 3}));
    bool threw = false;
    try { app::parse_position("1,2,3"); } catch (const InputError&) { threw = true; }
    assert(threw);
}

// Off-map (E6) and wall (E5) positions are refused with the reason.
static void test_check_endpoint() {
    const core::Grid g = ascii_grid({".#"});
    app::check_endpoint(g, {0, 0}, "start");  // fine, no throw
    auto message = [&](core::Position p) {
        try { app::check_endpoint(g, p, "target"); } catch (const InputError& e) { return std::string(e.what()); }
        return std::string();
    };
    assert(message({1, 0}) == "target (1, 0) is on a wall");
    assert(message({5, 0}) == "target (5, 0) is outside the 2x1 map");
    assert(message({0, -1}) == "target (0, -1) is outside the 2x1 map");
}

// Random picks are on ground, always different, and repeat for a seed.
static void test_random_endpoints() {
    const core::Grid g = ascii_grid({"..#",
                                     "#.."});
    for (std::uint32_t seed = 0; seed < 200; ++seed) {
        const auto [s, t] = app::pick_random_endpoints(g, seed);
        assert(g.is_walkable(s) && g.is_walkable(t) && !(s == t));
        assert(app::pick_random_endpoints(g, seed) == std::make_pair(s, t));
    }
    const core::Grid one = ascii_grid({".#", "##"});  // E22: a single ground tile
    bool threw = false;
    try { app::pick_random_endpoints(one, 1); } catch (const InputError&) { threw = true; }
    assert(threw);
}

int main() {
    test_parse_valid();
    test_parse_invalid();
    test_parse_position();
    test_check_endpoint();
    test_random_endpoints();
    std::cout << "test_cli: all passed\n";
    return 0;
}
