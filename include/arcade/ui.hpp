#pragma once

#include <string>

#include "arcade/score_store.hpp"

namespace arcade::ui {

/// Each game opens its own window, runs until the game ends or the player presses Escape or
/// closes the window, saves the score and prints it to the console. Returns the score.
int playSnake(ScoreStore& scores);
int playMaze(ScoreStore& scores);
int play2048(ScoreStore& scores);

/// Renders one frame of each game to <dir>/{snake,maze,2048}.png off-screen (no window is shown).
/// Returns the number of images written.
int renderScreenshots(const std::string& dir);

}  // namespace arcade::ui
