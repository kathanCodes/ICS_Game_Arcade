#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include <SFML/Graphics.hpp>
#include <deque>
#include <cstdlib>
#include <ctime>
#include "data_base.h"

const int WIDTH = 800;
const int HEIGHT = 600;
const int CELL_SIZE = 20;
const int ROWS = HEIGHT / CELL_SIZE;
const int COLS = WIDTH / CELL_SIZE;

enum Direction { UP, DOWN, LEFT, RIGHT };

struct SnakePart {
    int x, y;
};

void playSnakeGame(DBManager& db) {
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Snake Game");
    sf::Clock clock;
    float delay = 0.1f;
    float timer = 0;

    Direction dir = RIGHT;
    std::deque<SnakePart> snake = {{5, 5}, {4, 5}, {3, 5}};
    SnakePart food = {rand() % COLS, rand() % ROWS};

    int score = 0;

    sf::RectangleShape rect(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));

    while (window.isOpen()) {

        float time = clock.restart().asSeconds();
        timer += time;

        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                std::cout << "Game aborted.\n";
                return; // or window.close()
            }
            
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up && dir != DOWN) dir = UP;
                else if (event.key.code == sf::Keyboard::Down && dir != UP) dir = DOWN;
                else if (event.key.code == sf::Keyboard::Left && dir != RIGHT) dir = LEFT;
                else if (event.key.code == sf::Keyboard::Right && dir != LEFT) dir = RIGHT;
            }
        }

        if (timer >= delay) {
            timer = 0;

            // Move snake
            SnakePart newHead = snake.front();
            if (dir == UP) newHead.y--;
            if (dir == DOWN) newHead.y++;
            if (dir == LEFT) newHead.x--;
            if (dir == RIGHT) newHead.x++;

            // Check collision with walls or itself
            if (newHead.x < 0 || newHead.x >= COLS || newHead.y < 0 || newHead.y >= ROWS) {
                window.close(); break;
            }
            for (auto& part : snake) {
                if (part.x == newHead.x && part.y == newHead.y) {
                    window.close(); break;
                }
            }

            snake.push_front(newHead);

            // Check food
            if (newHead.x == food.x && newHead.y == food.y) {
                score++;
                food = {rand() % COLS, rand() % ROWS};
            } else {
                snake.pop_back(); // normal move
            }
        }

        // Render
        window.clear();

        // Draw food
        rect.setFillColor(sf::Color::Red);
        rect.setPosition(food.x * CELL_SIZE, food.y * CELL_SIZE);
        window.draw(rect);

        // Draw snake
        rect.setFillColor(sf::Color::Green);
        for (auto& part : snake) {
            rect.setPosition(part.x * CELL_SIZE, part.y * CELL_SIZE);
            window.draw(rect);
        }

        window.display();
    }

    // Save score to database
    db.updateHighScore("snake", score);
    std::cout << "Score: " << score << "\n";
    std::cout << "High Score: " << db.getHighScore("snake") << "\n";
}

#endif
