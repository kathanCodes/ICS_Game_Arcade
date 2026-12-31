#include <exception>
#include <iostream>
#include <string>

#include "arcade/menu.hpp"
#include "arcade/score_store.hpp"
#include "arcade/ui.hpp"

#ifndef ARCADE_VERSION
#define ARCADE_VERSION "dev"
#endif

namespace {

void printMenu(const arcade::ScoreStore& scores) {
    std::cout << "\n=== Game Hub ===\n"
              << "1. Snake  (best " << scores.highScore("snake") << ")\n"
              << "2. Maze   (best " << scores.highScore("maze") << ")\n"
              << "3. 2048   (best " << scores.highScore("2048") << ")\n"
              << "4. Exit\n"
              << "Choose an option: " << std::flush;
}

void usage() {
    std::cout << "Usage: arcade [--db PATH] [--screenshot DIR]\n"
                 "  --db PATH          high-score database (default: highscores.db in the current directory)\n"
                 "  --screenshot DIR   render one frame of each game to DIR/*.png without a window, then exit\n"
                 "  --version          print the version\n"
                 "In a game: arrow keys or WASD to move, Esc to return to the menu.\n";
}

}  // namespace

int main(int argc, char** argv) {
    std::string dbPath = "highscores.db";
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--db" && i + 1 < argc) {
            dbPath = argv[++i];
        } else if (arg == "--screenshot" && i + 1 < argc) {
            try {
                return arcade::ui::renderScreenshots(argv[++i]) == 3 ? 0 : 1;
            } catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << "\n";
                return 1;
            }
        } else if (arg == "--version") {
            std::cout << "arcade " << ARCADE_VERSION << "\n";
            return 0;
        } else if (arg == "-h" || arg == "--help") {
            usage();
            return 0;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            usage();
            return 2;
        }
    }

    try {
        arcade::ScoreStore scores(dbPath);
        std::string line;
        while (true) {
            printMenu(scores);
            if (!std::getline(std::cin, line)) {  // end of input: leave instead of looping forever
                std::cout << "\nGoodbye!\n";
                return 0;
            }
            const auto choice = arcade::parseMenuChoice(line);
            if (!choice) {
                std::cout << "Invalid option. Enter a number from 1 to 4.\n";
                continue;
            }
            switch (*choice) {
                case 1: std::cout << "Launching Snake...\n"; arcade::ui::playSnake(scores); break;
                case 2: std::cout << "Launching Maze...\n"; arcade::ui::playMaze(scores); break;
                case 3: std::cout << "Launching 2048...\n"; arcade::ui::play2048(scores); break;
                case 4: std::cout << "Goodbye!\n"; return 0;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
