#pragma once

#include <deque>
#include <random>

#include "arcade/common.hpp"

namespace arcade {

struct Point {
    int x, y;
    friend bool operator==(const Point& a, const Point& b) { return a.x == b.x && a.y == b.y; }
};

/// Snake rules on a cols x rows grid, independent of rendering and timing.
class SnakeGame {
public:
    SnakeGame(int cols, int rows, unsigned seed);

    /// Queues a direction for the next step. A reversal of the direction the snake last
    /// *moved* in is ignored, so two quick key presses cannot turn it into its own neck.
    void setDirection(Direction d);
    /// Advances one tick. Returns false once the snake has hit a wall or itself.
    bool step();

    bool alive() const { return alive_; }
    int score() const { return score_; }
    const std::deque<Point>& body() const { return body_; }
    Point food() const { return food_; }
    /// Places food at a given free cell (tests).
    void setFood(Point p) { food_ = p; }

private:
    void placeFood();

    int cols_, rows_;
    std::deque<Point> body_;
    Direction dir_ = Direction::Right;
    Direction moved_ = Direction::Right;
    Point food_{0, 0};
    int score_ = 0;
    bool alive_ = true;
    std::mt19937 rng_;
};

}  // namespace arcade
