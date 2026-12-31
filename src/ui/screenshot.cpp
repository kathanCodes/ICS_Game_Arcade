#include <filesystem>
#include <iostream>
#include <string>

#include "arcade/fonts.hpp"
#include "arcade/ui.hpp"
#include "render.hpp"

namespace arcade::ui {

namespace {

bool save(sf::RenderTexture& texture, const std::filesystem::path& path) {
    texture.display();
    const bool ok = texture.getTexture().copyToImage().saveToFile(path);
    std::cout << (ok ? "Wrote " : "Failed to write ") << path.string() << "\n";
    return ok;
}

}  // namespace

int renderScreenshots(const std::string& dir) {
    std::filesystem::create_directories(dir);
    const std::filesystem::path out(dir);
    int written = 0;

    SnakeGame snake(kSnakeWidth / kSnakeCell, kSnakeHeight / kSnakeCell, 7);
    for (int i = 0; i < 12; ++i) {
        if (i == 6) snake.setDirection(Direction::Down);
        snake.step();
    }
    sf::RenderTexture snakeTex({kSnakeWidth, kSnakeHeight});
    drawSnake(snakeTex, snake);
    written += save(snakeTex, out / "snake.png");

    const Maze maze(kMazeRows, kMazeCols, 7);
    sf::RenderTexture mazeTex({kMazeWidth, kMazeHeight});
    drawMaze(mazeTex, maze, 0, 0);
    written += save(mazeTex, out / "maze.png");

    Game2048 game(7);
    const Direction moves[] = {Direction::Left, Direction::Down, Direction::Right, Direction::Down};
    for (int i = 0; i < 40; ++i) game.move(moves[i % 4]);
    sf::Font font;
    const auto path = findFont();
    const bool haveFont = path && font.openFromFile(*path);
    sf::RenderTexture tex2048({k2048Size, k2048Size});
    draw2048(tex2048, game, haveFont ? &font : nullptr);
    written += save(tex2048, out / "2048.png");
    return written;
}

}  // namespace arcade::ui
