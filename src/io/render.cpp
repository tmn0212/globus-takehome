// render.cpp
// IO layer. Text drawing of a map and path. The path is drawn with
// box-drawing characters: for every path tile we record which neighbours it
// connects to, and pick the matching line piece.
#include "pathfinder/io/render.hpp"

#include <cstdio>
#include <string>
#include <vector>

namespace pathfinder::io {

namespace {

// ANSI colour codes, used only when colour is switched on.
constexpr const char* kReset = "\033[0m";
constexpr const char* kGroundColor = "\033[90m";     // dark grey
constexpr const char* kWallColor = "\033[32m";       // green, like the editor's elevated tiles
constexpr const char* kPathColor = "\033[1;33m";     // bold yellow
constexpr const char* kStartColor = "\033[1;30;42m"; // bold black on green
constexpr const char* kTargetColor = "\033[1;37;41m";// bold white on red
constexpr const char* kRulerColor = "\033[2m";       // dim

// Which neighbours a path tile connects to, as bit flags.
enum Link : unsigned { kUp = 1, kRight = 2, kDown = 4, kLeft = 8 };

// Direction of the single step from a to b, as a Link flag.
unsigned link_between(core::Position a, core::Position b) {
    if (b.y < a.y) return kUp;
    if (b.x > a.x) return kRight;
    if (b.y > a.y) return kDown;
    return kLeft;
}

// The line piece for a tile that connects to the given neighbours.
const char* path_glyph(unsigned links) {
    switch (links) {
        case kLeft | kRight: return "─";
        case kUp | kDown:    return "│";
        case kDown | kRight: return "┌";
        case kDown | kLeft:  return "┐";
        case kUp | kRight:   return "└";
        case kUp | kLeft:    return "┘";
        case kLeft: case kRight: return "─";
        case kUp: case kDown:    return "│";
        default:                 return "*";
    }
}

// Wraps text in a colour code when colour is on.
std::string paint(const std::string& text, const char* code, bool color) {
    return color ? code + text + kReset : text;
}

// Removes trailing spaces (used on the ruler lines).
std::string rtrim(std::string s) {
    while (!s.empty() && s.back() == ' ') s.pop_back();
    return s;
}

}  // namespace

// Marks every path tile with its links, then draws row by row. Each tile is
// two characters: a main glyph, then either "─" (path continues right) or a
// filler, so horizontal path runs join up.
std::string render_map(const core::Grid& grid, const core::Path* path,
                       std::optional<core::Position> start,
                       std::optional<core::Position> target, bool color) {
    std::vector<unsigned> links(grid.size(), 0);
    std::vector<bool> on_path(grid.size(), false);
    if (path) {
        for (std::size_t i = 0; i < path->size(); ++i) {
            const core::Position p = (*path)[i];
            if (!grid.in_bounds(p)) continue;
            on_path[grid.index(p)] = true;
            if (i > 0) links[grid.index(p)] |= link_between(p, (*path)[i - 1]);
            if (i + 1 < path->size()) links[grid.index(p)] |= link_between(p, (*path)[i + 1]);
        }
    }

    std::string out;
    // Rulers: tens digit (only for maps wider than 10), then units digit.
    if (grid.width() > 10) {
        std::string tens = "    ";
        for (int x = 0; x < grid.width(); ++x)
            tens += (x % 10 == 0) ? std::string(1, static_cast<char>('0' + (x / 10) % 10)) + " "
                                  : "  ";
        out += paint(rtrim(tens), kRulerColor, color) + "\n";
    }
    std::string units = "    ";
    for (int x = 0; x < grid.width(); ++x) units += std::string(1, static_cast<char>('0' + x % 10)) + " ";
    out += paint(rtrim(units), kRulerColor, color) + "\n";

    for (int y = 0; y < grid.height(); ++y) {
        char label[16];
        std::snprintf(label, sizeof label, "%3d ", y);
        out += paint(label, kRulerColor, color);
        for (int x = 0; x < grid.width(); ++x) {
            const core::Position p{x, y};
            const std::size_t i = grid.index(p);
            const std::string tail = (links[i] & kRight) ? "─" : " ";
            if (start && p == *start) {
                out += paint("S", kStartColor, color) + paint(tail, kPathColor, color);
            } else if (target && p == *target) {
                out += paint("T", kTargetColor, color) + paint(tail, kPathColor, color);
            } else if (on_path[i]) {
                out += paint(std::string(path_glyph(links[i])) + tail, kPathColor, color);
            } else if (grid.is_walkable(p)) {
                out += paint("· ", kGroundColor, color);
            } else {
                out += paint("██", kWallColor, color);
            }
        }
        out += '\n';
    }
    return out;
}

// Groups consecutive steps in the same direction: "→19 ↓16 ...".
std::string describe_moves(const core::Path& path) {
    std::string out;
    unsigned run_dir = 0;
    int run_len = 0;
    auto flush = [&] {
        if (run_len == 0) return;
        const char* arrow = run_dir == kUp ? "↑" : run_dir == kRight ? "→" : run_dir == kDown ? "↓" : "←";
        if (!out.empty()) out += ' ';
        out += arrow + std::to_string(run_len);
    };
    for (std::size_t i = 1; i < path.size(); ++i) {
        const unsigned d = link_between(path[i - 1], path[i]);
        if (d != run_dir) { flush(); run_dir = d; run_len = 0; }
        ++run_len;
    }
    flush();
    return out;
}

}  // namespace pathfinder::io
