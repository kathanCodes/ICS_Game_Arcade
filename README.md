# ICS Game Arcade

[![CI](https://github.com/kathanCodes/ICS_Game_Arcade/actions/workflows/ci.yml/badge.svg)](https://github.com/kathanCodes/ICS_Game_Arcade/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599c)
![SFML 3](https://img.shields.io/badge/SFML-3.0-8cc445)
![SQLite](https://img.shields.io/badge/SQLite-3-003b57)

A desktop game hub with three classic games, **Snake**, **Maze** and **2048**, written in C++ with SFML for graphics and SQLite for persistent high scores. It started as the ICS major project (2023).

> **About this version.** The original upload could not be built: the build file `makeFile` was empty and misnamed, and the code targeted the SFML 2 API, which current distributions no longer ship. Version 2.0 separates the game rules from the rendering so they can be unit-tested without a display. It ports the front-end to SFML 3, adds a CMake build, and fixes the gameplay and robustness bugs listed in [docs/REPORT.md](docs/REPORT.md).

| Snake | Maze | 2048 |
|:-----:|:----:|:----:|
| ![Snake](docs/screenshots/snake.png) | ![Maze](docs/screenshots/maze.png) | ![2048](docs/screenshots/2048.png) |

*These frames come from `arcade --screenshot docs/screenshots`, which renders each game off-screen.*

## Features

| Feature | Details | Status |
|---------|---------|--------|
| Game hub | Console menu with each game's best score; robust input (letters, blank lines and end of input are handled) | ✅ |
| Snake | 40 × 30 grid at 10 steps/s. Food never spawns on the snake; quick double key presses can't reverse it into itself; the head may enter the cell the tail is leaving | ✅ |
| Maze | 20 × 20 perfect maze (iterative depth-first backtracker), new every game. Visible goal square and timer; score = 1000 / seconds | ✅ |
| 2048 | Standard rules and scoring (each merge scores the new tile), tile colours, win notice at 2048, font auto-detection | ✅ |
| High scores | SQLite, one atomic UPSERT per score, parameterised queries, errors reported instead of ignored | ✅ |
| Controls | Arrow keys or WASD; Esc returns to the menu (the score is still saved) | ✅ |
| Off-screen renderer | `arcade --screenshot DIR` writes one PNG per game; used in CI | ✅ |

## Tech stack

C++17 · SFML 3 (graphics, window) · SQLite 3 · CMake ≥ 3.22 · CTest · GitHub Actions (Linux and macOS)

## Architecture

```mermaid
flowchart LR
  M[main.cpp<br/>menu, --db, --screenshot] --> UI
  subgraph UI [arcade executable: SFML 3]
    S[snake_ui] --- Z[maze_ui] --- T[game2048_ui]
    R[render.hpp<br/>draw functions] 
  end
  subgraph Core [arcade_core library: no SFML, unit-tested]
    SG[SnakeGame] 
    MZ[Maze]
    G[Game2048]
    DB[ScoreStore<br/>SQLite]
    F[fonts / menu parsing]
  end
  UI --> Core
  DB --> H[(highscores.db)]
  Tst[arcade_tests] --> Core
```

## Quick start

```bash
# Ubuntu 25.04+ / Debian 13+ (SFML 3 is packaged); on older systems CMake fetches SFML 3 itself
sudo apt install build-essential cmake libsfml-dev libsqlite3-dev
# macOS
brew install cmake sfml sqlite

make            # configure and build into ./build
make test       # unit tests and menu smoke tests
make run        # play (high scores go to ./highscores.db)
```

Windows, the core-only build, fonts and troubleshooting are covered in [SETUP.md](SETUP.md).

## Project structure

```
.
├── include/arcade/        # public headers: game rules, ScoreStore, menu, fonts, UI entry points
├── src/
│   ├── core/              # rules and storage (no SFML): game2048, maze, snake, score_store, menu, fonts
│   ├── ui/                # SFML 3 windows, shared draw functions, off-screen screenshots
│   └── main.cpp           # console menu and command-line options
├── tests/test_core.cpp    # 19 unit tests (no display needed)
├── docs/                  # REPORT.md, screenshots/
├── CMakeLists.txt         # targets: arcade_core, arcade, arcade_tests
├── Makefile               # make / make test / make run / make core
└── .github/workflows/ci.yml
```

## Testing

`arcade_tests` covers the following:

- **2048:** merge rules, including "no tile merges twice" ([2,2,4,0] → [4,4,0,0]), all four directions, scoring, no tile spawning on a non-move, game over and win.
- **Maze:** for 50 seeds, every maze is *perfect*: all 400 cells are reachable and exactly 399 passages are open (a spanning tree). Walls are symmetric and the border is closed.
- **Snake:** moving, growing, wall and self collisions, the tail-vacating rule, reversal protection, and food never spawning on the body (200 seeds).
- **ScoreStore:** keeps the maximum, persists to disk, stores names containing SQL metacharacters intact, and reports open failures.
- **Menu and fonts:** input parsing, and the `ARCADE_FONT` override.

CTest also checks that the menu exits on "4" and on end of input, and that `--version` works. CI builds the core on Linux and macOS with warnings as errors, builds the full game against SFML 3 on Linux, renders the screenshots under Xvfb, and uploads them with a Linux binary as artifacts.

## Deployment

This is a native desktop application: SFML opens OS windows and reads the keyboard directly. Vercel and Render host web services, so they can't run it. Builds come from CI instead: each run uploads a Linux x86-64 `arcade` binary as an artifact. See [docs/REPORT.md §7](docs/REPORT.md#7-deployment) for a web-port option.

## Roadmap

- In-window menu and game-over screens, replacing the console menu.
- Pause and restart keys; speed levels for Snake; maze sizes.
- Packaged releases (AppImage, macOS app bundle, Windows zip) from tagged CI runs.

## Documentation

- [SETUP.md](SETUP.md): prerequisites per OS, build options, running, troubleshooting
- [docs/REPORT.md](docs/REPORT.md): features, issues and resolutions, industry expectations, testing, limitations

## Licence

This is a course project (ICS major project, 2023). No open-source licence is granted, so all rights are reserved by the author.

## Author

Kathan Zula (B23CM1063) · GitHub [@kathanCodes](https://github.com/kathanCodes)
