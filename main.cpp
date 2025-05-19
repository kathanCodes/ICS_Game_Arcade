#include <iostream>
#include "data_base.h"
#include "snake_game.h"
#include "maze_game.h"
#include "game_2048.h"

void printMenu() {
    std::cout << "\n=== Game Hub Menu ===\n";
    std::cout << "1. Play Snake Game\n";
    std::cout << "2. Play Maze Game\n";
    std::cout << "3. Play 2048 Game\n";
    std::cout << "4. Exit\n";
    std::cout << "Choose an option: ";
}

int main() {
    DBManager db("highscores.db");  // Fixed typo here
    int choice;

    while (true) {
        printMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Launching Snake Game...\n";
                playSnakeGame(db);
                break;
            case 2:
                std::cout << "Launching Maze Game...\n";
                playMazeGame(db);
                break;
            case 3:
                std::cout << "Launching 2048 Game...\n";
                play2048Game(db);
                break;
            case 4:
                std::cout << "Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid option. Try again.\n";
        }
        choice = 0;
    }

    return 0;
}
