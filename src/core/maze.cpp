#include "arcade/maze.hpp"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <utility>

namespace arcade {

Maze::Maze(int rows, int cols, unsigned seed)
    : rows_(rows), cols_(cols), cells_(static_cast<std::size_t>(rows * cols)) {
    if (rows < 1 || cols < 1) throw std::invalid_argument("maze needs at least one cell");
    std::mt19937 rng(seed);
    std::vector<bool> visited(cells_.size(), false);
    std::stack<std::pair<int, int>> stack;
    visited[0] = true;
    stack.push({0, 0});

    while (!stack.empty()) {
        const auto [r, c] = stack.top();
        std::vector<std::pair<int, int>> next;
        if (r > 0 && !visited[static_cast<std::size_t>((r - 1) * cols_ + c)]) next.emplace_back(r - 1, c);
        if (r < rows_ - 1 && !visited[static_cast<std::size_t>((r + 1) * cols_ + c)]) next.emplace_back(r + 1, c);
        if (c > 0 && !visited[static_cast<std::size_t>(r * cols_ + c - 1)]) next.emplace_back(r, c - 1);
        if (c < cols_ - 1 && !visited[static_cast<std::size_t>(r * cols_ + c + 1)]) next.emplace_back(r, c + 1);
        if (next.empty()) {
            stack.pop();
            continue;
        }
        std::uniform_int_distribution<std::size_t> pick(0, next.size() - 1);
        const auto [nr, nc] = next[pick(rng)];
        if (nr == r - 1) {
            cell(r, c).top = false;
            cell(nr, nc).bottom = false;
        } else if (nr == r + 1) {
            cell(r, c).bottom = false;
            cell(nr, nc).top = false;
        } else if (nc == c - 1) {
            cell(r, c).left = false;
            cell(nr, nc).right = false;
        } else {
            cell(r, c).right = false;
            cell(nr, nc).left = false;
        }
        visited[static_cast<std::size_t>(nr * cols_ + nc)] = true;
        stack.push({nr, nc});
    }
}

bool Maze::canMove(int r, int c, Direction d) const {
    const MazeCell& m = at(r, c);
    switch (d) {
        case Direction::Up: return r > 0 && !m.top;
        case Direction::Down: return r < rows_ - 1 && !m.bottom;
        case Direction::Left: return c > 0 && !m.left;
        case Direction::Right: return c < cols_ - 1 && !m.right;
    }
    return false;
}

int Maze::reachableCells() const {
    std::vector<bool> seen(cells_.size(), false);
    std::queue<std::pair<int, int>> q;
    q.push({0, 0});
    seen[0] = true;
    int count = 0;
    while (!q.empty()) {
        const auto [r, c] = q.front();
        q.pop();
        ++count;
        const std::pair<Direction, std::pair<int, int>> steps[] = {
            {Direction::Up, {r - 1, c}}, {Direction::Down, {r + 1, c}},
            {Direction::Left, {r, c - 1}}, {Direction::Right, {r, c + 1}}};
        for (const auto& [d, rc] : steps) {
            if (!canMove(r, c, d)) continue;
            const auto idx = static_cast<std::size_t>(rc.first * cols_ + rc.second);
            if (!seen[idx]) {
                seen[idx] = true;
                q.push(rc);
            }
        }
    }
    return count;
}

int Maze::openPassages() const {
    int open = 0;
    for (int r = 0; r < rows_; ++r)
        for (int c = 0; c < cols_; ++c) {
            if (c + 1 < cols_ && !at(r, c).right) ++open;
            if (r + 1 < rows_ && !at(r, c).bottom) ++open;
        }
    return open;
}

int mazeScore(double seconds) { return static_cast<int>(1000.0 / std::max(seconds, 0.001)); }

}  // namespace arcade
