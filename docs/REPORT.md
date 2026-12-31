# A C++ Game Arcade with SFML and SQLite: Review, Refactoring and Verification

**Project report** · Kathan Zula (B23CM1063) · December 2026
Repository: `kathanCodes/ICS_Game_Arcade` · Course project: ICS major project (2023)

---

## Abstract

The ICS Game Arcade is a console-menu hub that launches three SFML games, Snake, Maze and 2048, and keeps per-game high scores in SQLite. As uploaded, it had six header files and a `main.cpp`, could not be built (its build file was an empty file named `makeFile`), and targeted the SFML 2 API, which current Linux distributions have replaced with SFML 3.

This report records the review and upgrade to version 2.0:

- The game rules were moved into a display-independent library, `arcade_core`, covered by 19 unit tests.
- The front-end was ported to SFML 3, with a CMake build that fetches SFML when it is not installed.
- Fifteen defects were fixed (§4). They range from a menu that loops forever on non-numeric input to food spawning inside the snake.
- An off-screen renderer was added so that CI can verify that every game draws.

The project now builds without warnings with `-Wall -Wextra -Wpedantic -Wconversion -Wshadow`. All tests pass locally against SFML 3.0.2 and SQLite 3.46.

## 1. Introduction

### 1.1 Background

Small games are a common vehicle for teaching event loops, state machines and persistence. They also show a classic design problem. When rules, rendering and input are written in one function, as in the original, the rules cannot be tested without a window. Separating a model from its view is the standard remedy.

### 1.2 Objectives

- Make the project build on current systems with a standard build tool.
- Fix the gameplay and robustness defects without changing the games' character (grid sizes, speeds, maze score formula).
- Make the rules testable headlessly and test them.
- Document building, running and the design.

### 1.3 Scope

All source files. Out of scope: new games, in-window menus and packaged installers (see §8).

## 2. System Overview

### 2.1 Architecture

```mermaid
flowchart TB
  main[main.cpp: menu, options] --> ui[src/ui: SFML windows and input]
  ui --> render[render.hpp: drawSnake / drawMaze / draw2048]
  render --> core
  ui --> core
  subgraph core [arcade_core: static library, no SFML]
    snake[SnakeGame] 
    maze[Maze]
    g2048[Game2048]
    store[ScoreStore: SQLite]
    menu[parseMenuChoice] 
    fonts[findFont]
  end
  shot[--screenshot: sf::RenderTexture] --> render
  tests[arcade_tests] --> core
```

Each game owns its rules in a class with no graphics dependency: `step()` / `move()` mutate state, and accessors expose it. Each UI file runs the event loop, translates keys into `Direction` values, and calls a shared draw function. The interactive window and the off-screen renderer use the same draw functions, so a screenshot shows exactly what a player sees.

### 2.2 Technology

C++17; SFML 3.0 (Graphics, Window, System); SQLite 3 through its C API; CMake 3.22+ with CTest and FetchContent; GitHub Actions on Ubuntu.

## 3. Features and Current Status

| Feature | Original | Now |
|---------|----------|-----|
| Build | None: `makeFile` empty and misnamed | CMake targets `arcade_core`, `arcade`, `arcade_tests`; a `Makefile` wrapper |
| Graphics library | SFML 2 API (does not compile against SFML 3) | SFML 3 API; fetched automatically if missing |
| Menu | `std::cin >> int` | Line-based parsing with validation; exits on end of input; shows best scores |
| Snake | Worked, with the defects S-1 to S-5 | Rules in `SnakeGame`; defects fixed |
| Maze | Worked; right and bottom borders off-screen | Rules in `Maze`; visible goal and timer; border fixed |
| 2048 | Worked if `arial.ttf` was in the working directory | Font search with an override; standard scoring; tile colours; win notice |
| High scores | SQLite; errors ignored; read-then-write | RAII `ScoreStore`; atomic UPSERT; exceptions on failure |
| Tests and CI | None | 19 unit tests, 3 CLI tests; CI on Linux |

## 4. Issues Identified and Resolutions

| ID | Issue | Resolution |
|----|-------|------------|
| B-1 | The build file is a 0-byte `makeFile`. `make` does not find it (it looks for `Makefile`/`makefile`), and it is empty anyway, so there was no build. | `CMakeLists.txt` plus a `Makefile` wrapper |
| B-2 | The code uses the SFML 2 API (`VideoMode(w, h)`, `pollEvent(event)`, `event.type`, `Font::loadFromFile`, `sf::Text` default construction). Ubuntu 26.04 packages SFML 3.0.2, where none of these compile. | Ported to SFML 3 (`std::optional` events, `getIf<KeyPressed>`, vector-based setters, `openFromFile`) |
| B-3 | Every function is defined, non-`inline`, in a header (with globals such as `int board[4][4]`). Including any header in a second translation unit breaks the one-definition rule. | Headers declare, `.cpp` files define; the 2048 board is a class member |
| M-1 | `std::cin >> choice` on non-numeric input sets the fail bit. The loop then prints the menu forever. On end of input it also loops forever. | `std::getline` + `parseMenuChoice`; end of input exits (tested) |
| M-2 | If the database cannot be opened, the constructor prints an error and continues with a failed handle. The insert and select errors are also ignored. | `ScoreStore` throws `std::runtime_error`; `main` reports it and exits with status 1 |
| M-3 | `updateHighScore` reads and then writes in two statements. | One `INSERT … ON CONFLICT DO UPDATE … WHERE excluded.highscore > scores.highscore` |
| S-1 | Food is placed with `rand()` anywhere, including on the snake's body | Food is drawn from the free cells only (tested over 200 seeds) |
| S-2 | Two key presses within one tick (e.g. Up then Left while moving Right) reverse the snake into its neck. The check compares against the *pending* direction, not the last *moved* one. | Reversal is checked against the last moved direction (tested) |
| S-3 | Moving into the cell the tail is vacating counts as a collision | The tail is excluded unless the snake grows that tick (tested) |
| S-4 | `rand()` is never seeded before Snake, so the first game's food sequence is the same on every launch | `std::mt19937` seeded from `std::random_device` per game |
| S-5 | Esc returns without saving the score, while closing the window saves it | Both end the game and save |
| Z-1 | The window is exactly 600 × 600 and the right and bottom walls are drawn at x = 600 / y = 600, so the outer border on those sides is invisible | The window is 2 px larger (see `docs/screenshots/maze.png`) |
| Z-2 | The goal is not shown, and `1000 / elapsed` is undefined for an elapsed time of 0 | A red goal square and a timer in the title; `mazeScore` guards against 0 |
| T-1 | 2048 loads `arial.ttf` from the working directory without checking the result. On Linux, where Arial is rarely installed there, the tiles have no numbers. | `findFont()` searches `$ARCADE_FONT`, `arial.ttf` and common system fonts, and warns if none is found |
| T-2 | The score is the *sum of the tiles on the board*, which is not 2048's scoring and rewards stalling. There is also a duplicated Esc handler, and closing the window does not save. | Standard scoring (each merge adds the new tile's value); one exit path that saves |

## 5. Industry Expectations and Improvements Implemented

| Expectation | Before | After |
|-------------|--------|-------|
| Reproducible build | None | CMake ≥ 3.22, release by default, `compile_commands.json`, install rule |
| Dependency handling | Manual | `find_package` with FetchContent fallback for SFML; works with CMake's new and old SQLite targets |
| Separation of concerns | Rules, input and drawing in one function per game | `arcade_core` (rules and storage), `src/ui` (SFML), shared draw functions |
| Testability | None | 19 headless unit tests and 3 CLI tests through CTest |
| Warnings | Unknown | Clean under `-Wall -Wextra -Wpedantic -Wconversion -Wshadow`; CI treats warnings as errors for the core |
| Resource safety | Raw `sqlite3*`, unchecked | RAII store and statement wrappers; non-copyable |
| Security | Parameterised queries (already good) | Kept; tested with a name containing SQL metacharacters |
| CI and artifacts | None | Linux core build with warnings as errors; a full SFML 3 build with Xvfb screenshots and a binary artifact |
| Documentation | None | README, SETUP, this report, `.editorconfig`, `.clang-format` |

## 6. Testing and Evaluation

### 6.1 Method

The rules were tested through their public interfaces, with fixed seeds. Structural properties were checked over many seeds:

- every generated maze is a spanning tree of the grid (all *n* cells reachable and exactly *n* − 1 passages open);
- food never lies on the body.

Edge cases were constructed directly with `setBoard` and `setFood`. The executable is tested through its command-line interface. Rendering is verified by drawing each game into an `sf::RenderTexture` and inspecting the PNGs.

### 6.2 Coverage

| Area | Tests |
|------|-------|
| 2048 | Merge-once rule, movement flag, four directions and scoring, no spawn on a non-move, game over and win, seeded reproducibility (6) |
| Maze | Perfect maze over 50 seeds and 1 × 1, wall symmetry and closed border, score guard (3) |
| Snake | Move and grow, wall death, reversal protection, self-collision and tail rule, food placement over 200 seeds (5) |
| ScoreStore | Maximum kept, persistence and quoting, open failure (3) |
| Menu and fonts | Input parsing, `ARCADE_FONT` priority (2) |
| CLI (CTest) | Exit on "4", exit on end of input after invalid input, `--version` (3) |

### 6.3 Results

- Local build (GCC 15.2, CMake 4.5, SFML 3.0.2, SQLite 3.46, Ubuntu 26.04): zero compiler or CMake warnings. `ctest`: 4/4 tests passed, including the 19 unit tests (0 failed checks).
- `arcade --screenshot` wrote `snake.png`, `maze.png` and `2048.png` (in `docs/screenshots/`). They show the snake and food, a closed maze border with the start and goal squares, and a 2048 board with coloured, numbered tiles.
- Interactive play was not automated. Key handling is a thin layer over the tested rules (`toDirection` → `setDirection` / `canMove` / `move`).

## 7. Deployment

Vercel and Render run web servers and static sites. A native SFML program needs a desktop window system and direct keyboard access, so neither platform can host it, on any tier. Distribution therefore uses CI artifacts: every run uploads a Linux x86-64 binary and the screenshots.

A web version would need either a WebAssembly port with Emscripten (SFML 3 does not officially support Emscripten, so the drawing layer would have to move to SDL2 or raylib) or a rewrite of the front-end in JavaScript over the same rules. The separation of rules from rendering makes either option practical.

## 8. Limitations and Future Work

- The menu is still console-based, so two windows are involved. An in-window menu and game-over screen would be more conventional.
- There is no pause or restart, and Snake speed and maze size are fixed.
- Windows (vcpkg) and macOS (Homebrew) builds are documented but not exercised in CI. The macOS job was removed after hosted runners repeatedly failed to start it.
- High scores are local and unauthenticated by design; there is no name entry.
- Packaged releases (AppImage, `.app`, zip) from tagged builds are not set up.

## References

1. SFML Team, "SFML 3.0 Migration Guide," sfml-dev.org, 2024.
2. SQLite Consortium, "UPSERT," sqlite.org/lang_upsert.html.
3. J. Buck, *Mazes for Programmers*, Pragmatic Bookshelf, 2015 (recursive backtracker).
4. G. Cirulli, "2048," 2014 (original game rules and scoring).
5. Kitware, "CMake Documentation: FetchContent," cmake.org.
