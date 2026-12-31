#pragma once

#include <SFML/Graphics.hpp>

#include "arcade/game2048.hpp"
#include "arcade/maze.hpp"
#include "arcade/snake.hpp"

namespace arcade::ui {

// Window sizes and drawing, shared by the interactive games and the off-screen renderer.
constexpr unsigned kSnakeWidth = 800, kSnakeHeight = 600;
constexpr int kSnakeCell = 20;
constexpr int kMazeRows = 20, kMazeCols = 20, kMazeCell = 30, kMazeWall = 2;
constexpr unsigned kMazeWidth = kMazeCols * kMazeCell + kMazeWall, kMazeHeight = kMazeRows * kMazeCell + kMazeWall;
constexpr unsigned k2048Size = 400;

void drawSnake(sf::RenderTarget& target, const SnakeGame& game);
void drawMaze(sf::RenderTarget& target, const Maze& maze, int playerRow, int playerCol);
/// `font` may be null, in which case tile numbers are not drawn.
void draw2048(sf::RenderTarget& target, const Game2048& game, const sf::Font* font);

}  // namespace arcade::ui
