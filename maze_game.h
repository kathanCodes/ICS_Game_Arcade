#ifndef MAZE_GAME_H
#define MAZE_GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <stack>
#include <ctime>
#include <cstdlib>
#include "data_base.h"

const int MAZE_ROWS = 20;
const int MAZE_COLS = 20;
const int MAZE_CELL_SIZE = 30;

struct Cell {
    bool visited = false;
    bool top = true, bottom = true, left = true, right = true;
};

void generateMaze(std::vector<std::vector<Cell>>& maze) {
    std::stack<std::pair<int, int>> stack;
    int totalCells = MAZE_ROWS * MAZE_COLS;
    int visitedCount = 1;

    maze[0][0].visited = true;
    stack.push({0, 0});

    while (!stack.empty()) {
        auto [r, c] = stack.top();
        std::vector<std::pair<int, int>> neighbors;

        // Check neighbors
        if (r > 0 && !maze[r - 1][c].visited) neighbors.emplace_back(r - 1, c);
        if (r < MAZE_ROWS - 1 && !maze[r + 1][c].visited) neighbors.emplace_back(r + 1, c);
        if (c > 0 && !maze[r][c - 1].visited) neighbors.emplace_back(r, c - 1);
        if (c < MAZE_COLS - 1 && !maze[r][c + 1].visited) neighbors.emplace_back(r, c + 1);

        if (!neighbors.empty()) {
            auto [nr, nc] = neighbors[rand() % neighbors.size()];
            if (nr == r - 1) {
                maze[r][c].top = false;
                maze[nr][nc].bottom = false;
            } else if (nr == r + 1) {
                maze[r][c].bottom = false;
                maze[nr][nc].top = false;
            } else if (nc == c - 1) {
                maze[r][c].left = false;
                maze[nr][nc].right = false;
            } else if (nc == c + 1) {
                maze[r][c].right = false;
                maze[nr][nc].left = false;
            }

            maze[nr][nc].visited = true;
            stack.push({nr, nc});
        } else {
            stack.pop();
        }
    }
}

void playMazeGame(DBManager& db) {
    srand(time(nullptr));

    std::vector<std::vector<Cell>> maze(MAZE_ROWS, std::vector<Cell>(MAZE_COLS));
    generateMaze(maze);

    sf::RenderWindow window(sf::VideoMode(MAZE_COLS * MAZE_CELL_SIZE, MAZE_ROWS * MAZE_CELL_SIZE), "Maze Game");
    sf::RectangleShape wall(sf::Vector2f(MAZE_CELL_SIZE, 2));
    sf::RectangleShape player(sf::Vector2f(MAZE_CELL_SIZE - 6, MAZE_CELL_SIZE - 6));
    player.setFillColor(sf::Color::Green);

    int pr = 0, pc = 0;
    sf::Clock timer;
    bool finished = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                std::cout << "Game aborted.\n";
                return;
            }
            
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::KeyPressed && !finished) {
                if (event.key.code == sf::Keyboard::Up && !maze[pr][pc].top && pr > 0) pr--;
                else if (event.key.code == sf::Keyboard::Down && !maze[pr][pc].bottom && pr < MAZE_ROWS - 1) pr++;
                else if (event.key.code == sf::Keyboard::Left && !maze[pr][pc].left && pc > 0) pc--;
                else if (event.key.code == sf::Keyboard::Right && !maze[pr][pc].right && pc < MAZE_COLS - 1) pc++;
            }
        }

        if (pr == MAZE_ROWS - 1 && pc == MAZE_COLS - 1 && !finished) {
            float elapsed = timer.getElapsedTime().asSeconds();
            int score = static_cast<int>(1000.0 / elapsed);  // Faster = better score
            db.updateHighScore("maze", score);
            std::cout << "Completed maze in " << elapsed << "s. Score = " << score << "\n";
            std::cout << "High Score: " << db.getHighScore("maze") << "\n";
            finished = true;
        }

        window.clear(sf::Color::Black);

        for (int r = 0; r < MAZE_ROWS; r++) {
            for (int c = 0; c < MAZE_COLS; c++) {
                int x = c * MAZE_CELL_SIZE;
                int y = r * MAZE_CELL_SIZE;

                wall.setFillColor(sf::Color::White);
                if (maze[r][c].top) {
                    wall.setSize(sf::Vector2f(MAZE_CELL_SIZE, 2));
                    wall.setPosition(x, y);
                    window.draw(wall);
                }
                if (maze[r][c].bottom) {
                    wall.setSize(sf::Vector2f(MAZE_CELL_SIZE, 2));
                    wall.setPosition(x, y + MAZE_CELL_SIZE);
                    window.draw(wall);
                }
                if (maze[r][c].left) {
                    wall.setSize(sf::Vector2f(2, MAZE_CELL_SIZE));
                    wall.setPosition(x, y);
                    window.draw(wall);
                }
                if (maze[r][c].right) {
                    wall.setSize(sf::Vector2f(2, MAZE_CELL_SIZE));
                    wall.setPosition(x + MAZE_CELL_SIZE, y);
                    window.draw(wall);
                }
            }
        }

        // Draw player
        player.setPosition(pc * MAZE_CELL_SIZE + 3, pr * MAZE_CELL_SIZE + 3);
        window.draw(player);

        window.display();
    }
}

#endif
