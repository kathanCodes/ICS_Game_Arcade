#include "arcade/game2048.hpp"

#include <algorithm>
#include <utility>
#include <vector>

namespace arcade {

int slideLine(Line& line, bool& moved) {
    Line packed{};
    int n = 0;
    for (int v : line)
        if (v != 0) packed[static_cast<std::size_t>(n++)] = v;

    Line out{};
    int points = 0;
    int o = 0;
    for (int i = 0; i < n; ++i) {
        const auto ui = static_cast<std::size_t>(i);
        if (i + 1 < n && packed[ui] == packed[ui + 1]) {
            out[static_cast<std::size_t>(o++)] = packed[ui] * 2;
            points += packed[ui] * 2;
            ++i;  // the partner tile is consumed: no tile merges twice in one move
        } else {
            out[static_cast<std::size_t>(o++)] = packed[ui];
        }
    }
    if (out != line) moved = true;
    line = out;
    return points;
}

Game2048::Game2048(unsigned seed) : rng_(seed) { reset(); }

void Game2048::reset() {
    for (auto& row : board_) row.fill(0);
    score_ = 0;
    addRandomTile();
    addRandomTile();
}

void Game2048::addRandomTile() {
    std::vector<std::pair<int, int>> empty;
    for (int i = 0; i < kBoardSize; ++i)
        for (int j = 0; j < kBoardSize; ++j)
            if (board_[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)] == 0) empty.emplace_back(i, j);
    if (empty.empty()) return;
    std::uniform_int_distribution<std::size_t> pick(0, empty.size() - 1);
    std::uniform_int_distribution<int> ten(0, 9);
    const auto [x, y] = empty[pick(rng_)];
    board_[static_cast<std::size_t>(x)][static_cast<std::size_t>(y)] = ten(rng_) == 0 ? 4 : 2;
}

bool Game2048::move(Direction d) {
    bool moved = false;
    for (int k = 0; k < kBoardSize; ++k) {
        // Copy row/column k into a line ordered towards the direction of travel.
        Line line{};
        for (int i = 0; i < kBoardSize; ++i) {
            const int r = (d == Direction::Left || d == Direction::Right) ? k : (d == Direction::Up ? i : kBoardSize - 1 - i);
            const int c = (d == Direction::Up || d == Direction::Down) ? k : (d == Direction::Left ? i : kBoardSize - 1 - i);
            line[static_cast<std::size_t>(i)] = board_[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
        }
        score_ += slideLine(line, moved);
        for (int i = 0; i < kBoardSize; ++i) {
            const int r = (d == Direction::Left || d == Direction::Right) ? k : (d == Direction::Up ? i : kBoardSize - 1 - i);
            const int c = (d == Direction::Up || d == Direction::Down) ? k : (d == Direction::Left ? i : kBoardSize - 1 - i);
            board_[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] = line[static_cast<std::size_t>(i)];
        }
    }
    if (moved) addRandomTile();
    return moved;
}

bool Game2048::isGameOver() const {
    for (int i = 0; i < kBoardSize; ++i)
        for (int j = 0; j < kBoardSize; ++j) {
            const int v = board_[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)];
            if (v == 0) return false;
            if (j + 1 < kBoardSize && v == board_[static_cast<std::size_t>(i)][static_cast<std::size_t>(j + 1)]) return false;
            if (i + 1 < kBoardSize && v == board_[static_cast<std::size_t>(i + 1)][static_cast<std::size_t>(j)]) return false;
        }
    return true;
}

int Game2048::maxTile() const {
    int m = 0;
    for (const auto& row : board_) m = std::max(m, *std::max_element(row.begin(), row.end()));
    return m;
}

bool Game2048::hasWon() const { return maxTile() >= 2048; }

}  // namespace arcade
