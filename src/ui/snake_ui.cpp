#include <iostream>
#include <random>
#include <string>

#include "arcade/ui.hpp"
#include "keys.hpp"
#include "render.hpp"

namespace arcade::ui {

void drawSnake(sf::RenderTarget& target, const SnakeGame& game) {
    sf::RectangleShape rect({kSnakeCell - 2.f, kSnakeCell - 2.f});
    target.clear();
    rect.setFillColor(sf::Color::Red);
    rect.setPosition({static_cast<float>(game.food().x * kSnakeCell), static_cast<float>(game.food().y * kSnakeCell)});
    target.draw(rect);
    rect.setFillColor(sf::Color::Green);
    for (const auto& p : game.body()) {
        rect.setPosition({static_cast<float>(p.x * kSnakeCell), static_cast<float>(p.y * kSnakeCell)});
        target.draw(rect);
    }
}

int playSnake(ScoreStore& scores) {
    constexpr float kTick = 0.1f;  // seconds per step, as in the original

    SnakeGame game(kSnakeWidth / kSnakeCell, kSnakeHeight / kSnakeCell, std::random_device{}());
    const int best = scores.highScore("snake");
    sf::RenderWindow window(sf::VideoMode({kSnakeWidth, kSnakeHeight}), "Snake");
    window.setFramerateLimit(60);
    sf::Clock clock;
    float timer = 0.f;

    while (window.isOpen() && game.alive()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) window.close();
                if (const auto d = toDirection(key->code)) game.setDirection(*d);
            }
        }
        timer += clock.restart().asSeconds();
        while (timer >= kTick && game.alive()) {
            timer -= kTick;
            game.step();
        }
        window.setTitle("Snake  |  score " + std::to_string(game.score()) + "  |  best " + std::to_string(best));
        drawSnake(window, game);
        window.display();
    }

    const bool record = scores.submit("snake", game.score());
    std::cout << (game.alive() ? "Game stopped. " : "Game over! ") << "Score: " << game.score()
              << (record ? "  (new high score)" : "") << "\nHigh score: " << scores.highScore("snake") << "\n";
    return game.score();
}

}  // namespace arcade::ui
