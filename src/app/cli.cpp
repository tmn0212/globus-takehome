// cli.cpp
// App layer. Implementation of the command-line rules in cli.hpp.
#include "cli.hpp"

#include <charconv>
#include <random>

namespace pathfinder::app {

namespace {

// Parses a whole decimal number that fills the whole string.
std::optional<long long> to_number(const std::string& s) {
    long long n = 0;
    const auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), n);
    if (ec != std::errc() || end != s.data() + s.size() || s.empty()) return std::nullopt;
    return n;
}

// "(x, y)" for messages.
std::string where(core::Position p) {
    return "(" + std::to_string(p.x) + ", " + std::to_string(p.y) + ")";
}

}  // namespace

// Lists every option with a one-line description.
std::string usage(const std::string& program) {
    return "usage: " + program + " <map.json> [options]\n"
           "  --start x,y    use this start instead of the map's start tile\n"
           "  --target x,y   use this target instead of the map's target tile\n"
           "  --random       pick start and target at random from ground tiles\n"
           "  --seed N       seed for --random, so a run can be repeated\n"
           "  -h, --help     show this help\n"
           "exit codes: 0 path found, 1 bad input, 2 no path\n";
}

// Walks the arguments once. Flags that take a value read the next argument.
Options parse_args(const std::vector<std::string>& args) {
    Options opt;
    std::vector<std::string> paths;
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& a = args[i];
        auto value = [&]() -> const std::string& {
            if (i + 1 >= args.size()) throw InputError(a + " needs a value");
            return args[++i];
        };
        if (a == "-h" || a == "--help") {
            opt.help = true;
        } else if (a == "--start") {
            opt.start = parse_position(value());
        } else if (a == "--target") {
            opt.target = parse_position(value());
        } else if (a == "--random") {
            opt.random = true;
        } else if (a == "--seed") {
            const std::string& v = value();
            const auto n = to_number(v);
            if (!n || *n < 0 || *n > UINT32_MAX)
                throw InputError("--seed must be a whole number from 0 to 4294967295, got '" + v + "'");
            opt.seed = static_cast<std::uint32_t>(*n);
        } else if (a.size() > 1 && a[0] == '-') {
            throw InputError("unknown option '" + a + "'");
        } else {
            paths.push_back(a);
        }
    }
    if (opt.help) return opt;
    if (paths.size() != 1)
        throw InputError("expected exactly one map file, got " + std::to_string(paths.size()));
    if (opt.random && (opt.start || opt.target))
        throw InputError("--random picks both positions; do not combine it with --start or --target");
    if (opt.seed && !opt.random) throw InputError("--seed only makes sense with --random");
    opt.map_path = paths[0];
    return opt;
}

// Splits at the single comma and parses both halves.
core::Position parse_position(const std::string& text) {
    const auto comma = text.find(',');
    const auto bad = [&] { return InputError("position must be x,y with whole numbers, got '" + text + "'"); };
    if (comma == std::string::npos) throw bad();
    const auto x = to_number(text.substr(0, comma));
    const auto y = to_number(text.substr(comma + 1));
    if (!x || !y || *x < INT32_MIN || *x > INT32_MAX || *y < INT32_MIN || *y > INT32_MAX) throw bad();
    return {static_cast<int>(*x), static_cast<int>(*y)};
}

// Outside is checked before wall, since a wall check needs a valid position.
void check_endpoint(const core::Grid& grid, core::Position p, const std::string& what) {
    if (!grid.in_bounds(p)) {
        throw InputError(what + " " + where(p) + " is outside the " + std::to_string(grid.width()) +
                         "x" + std::to_string(grid.height()) + " map");
    }
    if (!grid.is_walkable(p)) throw InputError(what + " " + where(p) + " is on a wall");
}

// Collects every ground tile, then draws two different ones. std::mt19937's
// output is fixed by the C++ standard, and we reduce it with % ourselves
// (distributions are not portable across compilers), so a seed gives the
// same pair everywhere.
std::pair<core::Position, core::Position> pick_random_endpoints(const core::Grid& grid,
                                                                std::uint32_t seed) {
    std::vector<core::Position> ground;
    for (int y = 0; y < grid.height(); ++y)
        for (int x = 0; x < grid.width(); ++x)
            if (grid.is_walkable({x, y})) ground.push_back({x, y});
    if (ground.size() < 2) {
        throw InputError("--random needs at least 2 ground tiles, the map has " +
                         std::to_string(ground.size()));
    }
    std::mt19937 rng(seed);
    const std::size_t a = rng() % ground.size();
    std::size_t b = rng() % (ground.size() - 1);
    if (b >= a) ++b;  // skip a, so start and target always differ
    return {ground[a], ground[b]};
}

}  // namespace pathfinder::app
