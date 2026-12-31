#pragma once

#include <random>
#include <vector>

#include "arcade/common.hpp"

namespace arcade {

struct MazeCell {
    bool top = true, bottom = true, left = true, right = true;
};

/// A perfect maze (exactly one path between any two cells), carved by an iterative
/// depth-first backtracker from the top-left cell.
class Maze {
public:
    Maze(int rows, int cols, unsigned seed);

    int rows() const { return rows_; }
    int cols() const { return cols_; }
    const MazeCell& at(int r, int c) const { return cells_[static_cast<std::size_t>(r * cols_ + c)]; }
    /// True if a player at (r, c) can step in direction d (no wall and inside the grid).
    bool canMove(int r, int c, Direction d) const;
    /// Number of cells reachable from (0, 0); equals rows * cols for a perfect maze.
    int reachableCells() const;
    /// Number of removed internal walls; equals rows * cols - 1 for a perfect maze.
    int openPassages() const;

private:
    MazeCell& cell(int r, int c) { return cells_[static_cast<std::size_t>(r * cols_ + c)]; }

    int rows_, cols_;
    std::vector<MazeCell> cells_;
};

/// Score for finishing a maze: 1000 / seconds, as in the original, guarded against zero.
int mazeScore(double seconds);

}  // namespace arcade
