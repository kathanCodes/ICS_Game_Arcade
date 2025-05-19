#ifndef GAME_2048_H
#define GAME_2048_H

#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "data_base.h"

const int SIZE_2048 = 4;
int board[SIZE_2048][SIZE_2048];

void addRandomTile() {
    std::vector<std::pair<int, int>> emptyTiles;
    for (int i = 0; i < SIZE_2048; ++i)
        for (int j = 0; j < SIZE_2048; ++j)
            if (board[i][j] == 0)
                emptyTiles.emplace_back(i, j);
    if (!emptyTiles.empty()) {
        auto [x, y] = emptyTiles[rand() % emptyTiles.size()];
        board[x][y] = (rand() % 10 == 0) ? 4 : 2;
    }
}

void initBoard() {
    std::srand(std::time(0));
    for (int i = 0; i < SIZE_2048; ++i)
        for (int j = 0; j < SIZE_2048; ++j)
            board[i][j] = 0;
    addRandomTile();
    addRandomTile();
}

bool slideAndMergeRow(int row[SIZE_2048]) {
    bool moved = false;
    int tmp[SIZE_2048] = {0};
    int pos = 0;

    for (int i = 0; i < SIZE_2048; ++i)
        if (row[i] != 0)
            tmp[pos++] = row[i];

    for (int i = 0; i < SIZE_2048 - 1; ++i) {
        if (tmp[i] != 0 && tmp[i] == tmp[i + 1]) {
            tmp[i] *= 2;
            tmp[i + 1] = 0;
            moved = true;
        }
    }

    int finalRow[SIZE_2048] = {0};
    pos = 0;
    for (int i = 0; i < SIZE_2048; ++i)
        if (tmp[i] != 0)
            finalRow[pos++] = tmp[i];

    for (int i = 0; i < SIZE_2048; ++i) {
        if (row[i] != finalRow[i]) {
            moved = true;
            row[i] = finalRow[i];
        }
    }
    return moved;
}

bool moveBoard(int direction) {
    // 0: Left, 1: Right, 2: Up, 3: Down
    bool moved = false;
    int temp[SIZE_2048];

    if (direction == 0 || direction == 1) {
        for (int i = 0; i < SIZE_2048; ++i) {
            for (int j = 0; j < SIZE_2048; ++j)
                temp[j] = (direction == 0) ? board[i][j] : board[i][SIZE_2048 - 1 - j];

            if (slideAndMergeRow(temp)) moved = true;

            for (int j = 0; j < SIZE_2048; ++j)
                board[i][(direction == 0) ? j : SIZE_2048 - 1 - j] = temp[j];
        }
    } else {
        for (int j = 0; j < SIZE_2048; ++j) {
            for (int i = 0; i < SIZE_2048; ++i)
                temp[i] = (direction == 2) ? board[i][j] : board[SIZE_2048 - 1 - i][j];

            if (slideAndMergeRow(temp)) moved = true;

            for (int i = 0; i < SIZE_2048; ++i)
                board[(direction == 2) ? i : SIZE_2048 - 1 - i][j] = temp[i];
        }
    }

    if (moved) addRandomTile();
    return moved;
}

bool isGameOver() {
    for (int i = 0; i < SIZE_2048; ++i)
        for (int j = 0; j < SIZE_2048; ++j)
            if (board[i][j] == 0) return false;

    for (int i = 0; i < SIZE_2048; ++i)
        for (int j = 0; j < SIZE_2048 - 1; ++j)
            if (board[i][j] == board[i][j + 1]) return false;

    for (int j = 0; j < SIZE_2048; ++j)
        for (int i = 0; i < SIZE_2048 - 1; ++i)
            if (board[i][j] == board[i + 1][j]) return false;

    return true;
}

int calculateScore() {
    int score = 0;
    for (int i = 0; i < SIZE_2048; ++i)
        for (int j = 0; j < SIZE_2048; ++j)
            score += board[i][j];
    return score;
}

void play2048Game(DBManager& db) {
    initBoard();

    sf::RenderWindow window(sf::VideoMode(400, 400), "2048 Game");
    sf::Font font;
    font.loadFromFile("arial.ttf");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            // Abort game if Escape is pressed
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                std::cout << "Game aborted.\n";
                return; // or window.close()
            }   
            
            if (event.type == sf::Event::Closed || 
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                std::cout << "Game aborted.\n";
                return;
            }

            if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                    case sf::Keyboard::Left:
                        moveBoard(0);
                        break;
                    case sf::Keyboard::Right:
                        moveBoard(1);
                        break;
                    case sf::Keyboard::Up:
                        moveBoard(2);
                        break;
                    case sf::Keyboard::Down:
                        moveBoard(3);
                        break;
                    default: break;
                }
            }
        }

        window.clear(sf::Color::White);

        for (int i = 0; i < SIZE_2048; ++i) {
            for (int j = 0; j < SIZE_2048; ++j) {
                sf::RectangleShape cell(sf::Vector2f(90, 90));
                cell.setPosition(j * 100 + 5, i * 100 + 5);
                cell.setFillColor(board[i][j] ? sf::Color(200, 200, 100) : sf::Color(230, 230, 230));
                window.draw(cell);

                if (board[i][j]) {
                    sf::Text text;
                    text.setFont(font);
                    text.setString(std::to_string(board[i][j]));
                    text.setCharacterSize(24);
                    text.setFillColor(sf::Color::Black);
                    sf::FloatRect rect = text.getLocalBounds();
                    text.setOrigin(rect.left + rect.width / 2, rect.top + rect.height / 2);
                    text.setPosition(j * 100 + 50, i * 100 + 50);
                    window.draw(text);
                }
            }
        }

        window.display();

        if (isGameOver()) {
            int finalScore = calculateScore();
            std::cout << "Game Over! Score: " << finalScore << "\n";
            db.updateHighScore("2048", finalScore);
            sf::sleep(sf::seconds(2));
            window.close();
        }
    }
}

#endif
