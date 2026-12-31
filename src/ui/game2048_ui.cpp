#include <iostream>
#include <random>
#include <string>

#include "arcade/fonts.hpp"
#include "arcade/game2048.hpp"
#include "arcade/ui.hpp"
#include "keys.hpp"
#include "render.hpp"

namespace arcade::ui {

namespace {

sf::Color tileColour(int v) {
    switch (v) {
        case 0: return {205, 193, 180};
        case 2: return {238, 228, 218};
        case 4: return {237, 224, 200};
        case 8: return {242, 177, 121};
        case 16: return {245, 149, 99};
        case 32: return {246, 124, 95};
        case 64: return {246, 94, 59};
        case 128: return {237, 207, 114};
        case 256: return {237, 204, 97};
        case 512: return {237, 200, 80};
        case 1024: return {237, 197, 63};
        default: return {237, 194, 46};
    }
}

}  // namespace

void draw2048(sf::RenderTarget& target, const Game2048& game, const sf::Font* font) {
    constexpr float kTile = 90.f, kStep = 100.f;
    target.clear(sf::Color(187, 173, 160));
    sf::RectangleShape cell({kTile, kTile});
    for (int i = 0; i < kBoardSize; ++i)
        for (int j = 0; j < kBoardSize; ++j) {
            const int v = game.board()[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)];
            cell.setPosition({static_cast<float>(j) * kStep + 5.f, static_cast<float>(i) * kStep + 5.f});
            cell.setFillColor(tileColour(v));
            target.draw(cell);
            if (v && font) {
                sf::Text text(*font, std::to_string(v), v < 1000 ? 32u : 24u);
                text.setFillColor(v <= 4 ? sf::Color(119, 110, 101) : sf::Color::White);
                const sf::FloatRect b = text.getLocalBounds();
                text.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
                text.setPosition({static_cast<float>(j) * kStep + 50.f, static_cast<float>(i) * kStep + 50.f});
                target.draw(text);
            }
        }
}

int play2048(ScoreStore& scores) {
    sf::Font font;
    const auto path = findFont();
    const bool haveFont = path && font.openFromFile(*path);
    if (!haveFont)
        std::cerr << "Warning: no font found, so tile numbers are hidden. Set ARCADE_FONT to a .ttf file.\n";

    Game2048 game(std::random_device{}());
    const int best = scores.highScore("2048");
    sf::RenderWindow window(sf::VideoMode({k2048Size, k2048Size}), "2048");
    window.setFramerateLimit(60);
    bool won = false;

    while (window.isOpen() && !game.isGameOver()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) window.close();
                if (const auto d = toDirection(key->code)) game.move(*d);
            }
        }
        if (game.hasWon() && !won) {
            won = true;
            std::cout << "You reached 2048! Keep going for a higher score.\n";
        }
        window.setTitle("2048  |  score " + std::to_string(game.score()) + "  |  best " + std::to_string(best));

        draw2048(window, game, haveFont ? &font : nullptr);
        window.display();
    }

    if (game.isGameOver()) {
        std::cout << "Game over! ";
        sf::sleep(sf::seconds(1.5f));
    } else {
        std::cout << "Game stopped. ";
    }
    const bool record = scores.submit("2048", game.score());
    std::cout << "Score: " << game.score() << (record ? "  (new high score)" : "")
              << "\nHigh score: " << scores.highScore("2048") << "\n";
    return game.score();
}

}  // namespace arcade::ui
