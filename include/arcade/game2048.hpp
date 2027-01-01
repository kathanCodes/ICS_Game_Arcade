#pragma once

#include <array>
#include <random>

#include "arcade/common.hpp"

namespace arcade {

constexpr int kBoardSize = 4;
using Line = std::array<int, kBoardSize>;

/// Slides and merges one line towards index 0. Each tile merges at most once per move.
/// Returns the points gained (the sum of the merged tiles) and sets `moved` if the line changed.
int slideLine(Line& line, bool& moved);

/// The 2048 rules, independent of rendering. Scoring follows the original game:
/// every merge adds the value of the new tile.
class Game2048 {
public:
    using Board = std::array<Line, kBoardSize>;

    explicit Game2048(unsigned seed = std::random_device{}());

    void reset();
    /// Applies a move. If any tile moved, a new tile (2 with p = 0.9, else 4) is added. Returns whether it moved.
    bool move(Direction d);
    bool isGameOver() const;
    bool hasWon() const;
    int score() const { return score_; }
    int maxTile() const;
    const Board& board() const { return board_; }
    /// Replaces the board (tests and save games); the score is unchanged.
    void setBoard(const Board& board) { board_ = board; }

private:
    void addRandomTile();

    Board board_{};
    int score_ = 0;
    std::mt19937 rng_;
};

}  // namespace arcade
