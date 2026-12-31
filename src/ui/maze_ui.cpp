#include <iostream>
#include <random>
#include <string>

#include "arcade/ui.hpp"
#include "keys.hpp"
#include "render.hpp"

namespace arcade::ui {

void drawMaze(sf::RenderTarget& target, const Maze& maze, int playerRow, int playerCol) {
    constexpr float cell = kMazeCell, wallW = kMazeWall;
    target.clear(sf::Color::Black);
    sf::RectangleShape wall;
    wall.setFillColor(sf::Color::White);
    for (int r = 0; r < maze.rows(); ++r)
        for (int c = 0; c < maze.cols(); ++c) {
            const float x = static_cast<float>(c) * cell, y = static_cast<float>(r) * cell;
            const MazeCell& m = maze.at(r, c);
            auto draw = [&](sf::Vector2f size, sf::Vector2f pos) {
                wall.setSize(size);
                wall.setPosition(pos);
                target.draw(wall);
            };
            if (m.top) draw({cell + wallW, wallW}, {x, y});
            if (m.bottom) draw({cell + wallW, wallW}, {x, y + cell});
            if (m.left) draw({wallW, cell + wallW}, {x, y});
            if (m.right) draw({wallW, cell + wallW}, {x + cell, y});
        }
    sf::RectangleShape square({cell - 6.f, cell - 6.f});
    square.setFillColor(sf::Color(200, 60, 60));  // goal
    square.setPosition({static_cast<float>(maze.cols() - 1) * cell + 3.f, static_cast<float>(maze.rows() - 1) * cell + 3.f});
    target.draw(square);
    square.setFillColor(sf::Color::Green);  // player
    square.setPosition({static_cast<float>(playerCol) * cell + 3.f, static_cast<float>(playerRow) * cell + 3.f});
    target.draw(square);
}

int playMaze(ScoreStore& scores) {
    const Maze maze(kMazeRows, kMazeCols, std::random_device{}());
    // The extra kMazeWall pixels keep the right and bottom border walls inside the window.
    sf::RenderWindow window(sf::VideoMode({kMazeWidth, kMazeHeight}), "Maze");
    window.setFramerateLimit(60);

    int pr = 0, pc = 0, score = 0;
    bool finished = false;
    sf::Clock timer;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) window.close();
                const auto d = toDirection(key->code);
                if (d && !finished && maze.canMove(pr, pc, *d)) {
                    pr += (*d == Direction::Down) - (*d == Direction::Up);
                    pc += (*d == Direction::Right) - (*d == Direction::Left);
                }
            }
        }
        if (!finished && pr == kMazeRows - 1 && pc == kMazeCols - 1) {
            const float elapsed = timer.getElapsedTime().asSeconds();
            score = mazeScore(elapsed);
            const bool record = scores.submit("maze", score);
            std::cout << "Completed the maze in " << elapsed << " s. Score: " << score
                      << (record ? "  (new high score)" : "") << "\nHigh score: " << scores.highScore("maze") << "\n";
            finished = true;
            window.setTitle("Maze  |  solved! score " + std::to_string(score) + "  |  Esc to return");
        } else if (!finished) {
            window.setTitle("Maze  |  " + std::to_string(static_cast<int>(timer.getElapsedTime().asSeconds())) +
                            " s  |  reach the red square");
        }
        drawMaze(window, maze, pr, pc);
        window.display();
    }
    if (!finished) std::cout << "Maze abandoned.\n";
    return score;
}

}  // namespace arcade::ui
