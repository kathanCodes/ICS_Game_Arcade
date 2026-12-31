#include "arcade/snake.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace arcade {

SnakeGame::SnakeGame(int cols, int rows, unsigned seed) : cols_(cols), rows_(rows), rng_(seed) {
    if (cols < 6 || rows < 1) throw std::invalid_argument("grid too small for the starting snake");
    body_ = {{5, rows / 2}, {4, rows / 2}, {3, rows / 2}};
    placeFood();
}

void SnakeGame::setDirection(Direction d) {
    if (d != opposite(moved_)) dir_ = d;
}

bool SnakeGame::step() {
    if (!alive_) return false;
    Point head = body_.front();
    switch (dir_) {
        case Direction::Up: --head.y; break;
        case Direction::Down: ++head.y; break;
        case Direction::Left: --head.x; break;
        case Direction::Right: ++head.x; break;
    }
    moved_ = dir_;

    if (head.x < 0 || head.x >= cols_ || head.y < 0 || head.y >= rows_) {
        alive_ = false;
        return false;
    }
    const bool eats = head == food_;
    // The tail moves away this tick unless the snake grows, so stepping into it is legal.
    const auto end = eats ? body_.end() : std::prev(body_.end());
    if (std::find(body_.begin(), end, head) != end) {
        alive_ = false;
        return false;
    }
    body_.push_front(head);
    if (eats) {
        ++score_;
        placeFood();
    } else {
        body_.pop_back();
    }
    return true;
}

void SnakeGame::placeFood() {
    std::vector<Point> free;
    for (int y = 0; y < rows_; ++y)
        for (int x = 0; x < cols_; ++x)
            if (std::find(body_.begin(), body_.end(), Point{x, y}) == body_.end()) free.push_back({x, y});
    if (free.empty()) {  // the snake fills the board: nothing left to eat
        food_ = {-1, -1};
        return;
    }
    std::uniform_int_distribution<std::size_t> pick(0, free.size() - 1);
    food_ = free[pick(rng_)];
}

}  // namespace arcade
