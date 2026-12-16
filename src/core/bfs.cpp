// bfs.cpp
// Core layer. Breadth-first search for the shortest 4-way path on a Grid.
// BFS visits tiles in rings of equal distance from the start, so the first
// time it reaches the goal it has found a shortest path.
#include "pathfinder/core/bfs.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <queue>

namespace pathfinder::core {

namespace {

// Fixed order: up, right, down, left. Changing it changes which of several
// equally short paths is returned, never the path length.
constexpr std::array<Position, 4> kSteps{{{0, -1}, {1, 0}, {0, 1}, {-1, 0}}};

// Marks a tile that has not been reached yet.
constexpr std::size_t kNoParent = static_cast<std::size_t>(-1);

// Walks the parent links back from goal to start, then reverses them, so the
// path reads start -> goal.
Path rebuild_path(const Grid& grid, const std::vector<std::size_t>& parent, Position start,
                  Position goal) {
    Path path;
    std::size_t i = grid.index(goal);
    const std::size_t start_i = grid.index(start);
    const auto width = static_cast<std::size_t>(grid.width());
    while (true) {
        path.push_back({static_cast<int>(i % width), static_cast<int>(i / width)});
        if (i == start_i) break;
        i = parent[i];
    }
    std::reverse(path.begin(), path.end());
    return path;
}

}  // namespace

// See bfs.hpp for the contract. Steps: check the endpoints, then search
// outward from start one ring at a time until goal is reached or the queue
// runs out.
std::optional<Path> find_path(const Grid& grid, Position start, Position goal) {
    if (!grid.is_walkable(start) || !grid.is_walkable(goal)) return std::nullopt;
    if (start == goal) return Path{start};

    // parent[i] is the cell we reached i from. It doubles as the visited set.
    std::vector<std::size_t> parent(grid.size(), kNoParent);
    parent[grid.index(start)] = grid.index(start);

    std::queue<Position> frontier;
    frontier.push(start);

    while (!frontier.empty()) {
        const Position cur = frontier.front();
        frontier.pop();

        for (const Position step : kSteps) {
            const Position next{cur.x + step.x, cur.y + step.y};
            if (!grid.is_walkable(next) || parent[grid.index(next)] != kNoParent) continue;

            parent[grid.index(next)] = grid.index(cur);
            if (next == goal) return rebuild_path(grid, parent, start, goal);
            frontier.push(next);
        }
    }
    return std::nullopt;
}

}  // namespace pathfinder::core
