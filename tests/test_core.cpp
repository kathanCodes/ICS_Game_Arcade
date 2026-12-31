// Unit tests for the game logic, high-score store and menu parsing. No window or display needed.
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "arcade/fonts.hpp"
#include "arcade/game2048.hpp"
#include "arcade/maze.hpp"
#include "arcade/menu.hpp"
#include "arcade/score_store.hpp"
#include "arcade/snake.hpp"

using namespace arcade;

namespace {

int failures = 0;
std::vector<std::pair<std::string, std::function<void()>>>& registry() {
    static std::vector<std::pair<std::string, std::function<void()>>> r;
    return r;
}
struct Register {
    Register(const char* name, std::function<void()> fn) { registry().emplace_back(name, std::move(fn)); }
};

#define TEST(name)                                  \
    static void name();                             \
    static const Register reg_##name(#name, name); \
    static void name()
#define CHECK(cond)                                                                       \
    do {                                                                                  \
        if (!(cond)) {                                                                    \
            ++failures;                                                                   \
            std::cerr << __FILE__ << ":" << __LINE__ << ": CHECK failed: " #cond "\n"; \
        }                                                                                 \
    } while (0)

Line slid(Line line, int* points = nullptr, bool* movedOut = nullptr) {
    bool moved = false;
    const int p = slideLine(line, moved);
    if (points) *points = p;
    if (movedOut) *movedOut = moved;
    return line;
}

}  // namespace

// ---------------------------------------------------------------- 2048
TEST(slide_merges_each_tile_once) {
    int pts = 0;
    CHECK((slid({2, 2, 2, 2}, &pts) == Line{4, 4, 0, 0}) && pts == 8);
    CHECK((slid({2, 2, 4, 0}, &pts) == Line{4, 4, 0, 0}) && pts == 4);  // the new 4 must not merge again
    CHECK((slid({4, 0, 0, 4}, &pts) == Line{8, 0, 0, 0}) && pts == 8);
    CHECK((slid({2, 4, 8, 16}, &pts) == Line{2, 4, 8, 16}) && pts == 0);
    CHECK((slid({0, 0, 2, 2}) == Line{4, 0, 0, 0}));
}

TEST(slide_reports_movement) {
    bool moved = true;
    slid({2, 4, 8, 16}, nullptr, &moved);
    CHECK(!moved);
    slid({0, 2, 0, 0}, nullptr, &moved);
    CHECK(moved);
}

TEST(move_in_all_directions_and_score) {
    Game2048 g(1);
    g.setBoard({{{2, 2, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 4}}});
    CHECK(g.move(Direction::Left));
    CHECK(g.board()[0][0] == 4 && g.score() == 4);
    g.setBoard({{{2, 0, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}});
    CHECK(g.move(Direction::Down) && g.board()[3][0] == 4);
    g.setBoard({{{2, 0, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}});
    CHECK(g.move(Direction::Up) && g.board()[0][0] == 4);
    g.setBoard({{{0, 0, 8, 8}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}});
    CHECK(g.move(Direction::Right) && g.board()[0][3] == 16);
}

TEST(no_tile_spawns_when_nothing_moves) {
    Game2048 g(3);
    const Game2048::Board full{{{2, 4, 2, 4}, {4, 2, 4, 2}, {2, 4, 2, 4}, {4, 2, 4, 0}}};
    g.setBoard(full);
    CHECK(!g.move(Direction::Up) && g.board() == full);
    g.setBoard({{{2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}});
    const auto before = g.board();
    CHECK(!g.move(Direction::Left) && g.board() == before);
}

TEST(game_over_detection) {
    Game2048 g(0);
    g.setBoard({{{2, 4, 2, 4}, {4, 2, 4, 2}, {2, 4, 2, 4}, {4, 2, 4, 2}}});
    CHECK(g.isGameOver());
    g.setBoard({{{2, 4, 2, 4}, {4, 2, 4, 2}, {2, 4, 2, 4}, {4, 2, 4, 4}}});
    CHECK(!g.isGameOver());
    g.setBoard({{{2048, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}});
    CHECK(g.hasWon() && g.maxTile() == 2048);
}

TEST(seeded_games_are_reproducible) {
    Game2048 a(42), b(42);
    CHECK(a.board() == b.board());
    int tiles = 0;
    for (const auto& row : a.board())
        for (int v : row) tiles += v != 0;
    CHECK(tiles == 2);
}

// ---------------------------------------------------------------- maze
TEST(maze_is_perfect_for_many_seeds) {
    for (unsigned seed = 0; seed < 50; ++seed) {
        const Maze m(20, 20, seed);
        CHECK(m.reachableCells() == 400);
        CHECK(m.openPassages() == 399);  // a spanning tree: connected and loop-free
    }
    const Maze tiny(1, 1, 0);
    CHECK(tiny.reachableCells() == 1 && tiny.openPassages() == 0);
}

TEST(maze_walls_are_consistent_and_border_closed) {
    const Maze m(12, 9, 7);
    for (int r = 0; r < m.rows(); ++r)
        for (int c = 0; c < m.cols(); ++c) {
            if (c + 1 < m.cols()) CHECK(m.at(r, c).right == m.at(r, c + 1).left);
            if (r + 1 < m.rows()) CHECK(m.at(r, c).bottom == m.at(r + 1, c).top);
            CHECK(m.canMove(r, c, Direction::Right) == (c + 1 < m.cols() && !m.at(r, c).right));
        }
    for (int c = 0; c < m.cols(); ++c) CHECK(m.at(0, c).top && m.at(m.rows() - 1, c).bottom);
    for (int r = 0; r < m.rows(); ++r) CHECK(m.at(r, 0).left && m.at(r, m.cols() - 1).right);
}

TEST(maze_score) {
    CHECK(mazeScore(10.0) == 100);
    CHECK(mazeScore(0.0) == 1000000);  // guarded: no division by zero
}

// ---------------------------------------------------------------- snake
TEST(snake_moves_and_grows) {
    SnakeGame s(20, 10, 1);
    const Point head = s.body().front();
    s.setFood({head.x + 1, head.y});
    CHECK(s.step() && s.score() == 1 && s.body().size() == 4);
    s.setFood({0, 0});
    CHECK(s.step() && s.body().size() == 4 && s.body().front().x == head.x + 2);
}

TEST(snake_dies_on_wall) {
    SnakeGame s(8, 3, 1);
    s.setFood({0, 0});
    int steps = 0;
    while (s.step()) ++steps;
    CHECK(!s.alive() && steps == 2);  // head starts at x = 5 on an 8-wide grid
}

TEST(snake_ignores_reversal_even_with_two_quick_presses) {
    SnakeGame s(20, 10, 1);
    s.setFood({0, 0});
    s.setDirection(Direction::Left);  // reversal of Right: ignored
    CHECK(s.step() && s.body().front().x == 6);
    s.setDirection(Direction::Up);    // within one tick: Up, then Left
    s.setDirection(Direction::Left);  // Left reverses the last *moved* direction (Right): ignored
    CHECK(s.step() && s.alive());
    CHECK(s.body().front().y == 4);   // moved Up
}

TEST(snake_self_collision_and_tail_rule) {
    // Grow to length 5, then turn in a tight square back into the body.
    SnakeGame s(20, 10, 1);
    for (int i = 0; i < 2; ++i) {
        const Point h = s.body().front();
        s.setFood({h.x + 1, h.y});
        s.step();
    }
    s.setFood({0, 0});
    s.setDirection(Direction::Down);
    s.step();
    s.setDirection(Direction::Left);
    s.step();
    s.setDirection(Direction::Up);
    CHECK(!s.step() && !s.alive());

    // Length 4 in a 2x2 loop: the head may enter the cell the tail is leaving.
    SnakeGame t(20, 10, 1);
    const Point h = t.body().front();
    t.setFood({h.x + 1, h.y});
    t.step();
    t.setFood({0, 0});
    t.setDirection(Direction::Down);
    t.step();
    t.setDirection(Direction::Left);
    t.step();
    t.setDirection(Direction::Up);
    CHECK(t.step() && t.alive());
}

TEST(food_never_spawns_on_the_snake) {
    for (unsigned seed = 0; seed < 200; ++seed) {
        const SnakeGame s(6, 1, seed);  // 6 cells, 3 occupied
        const Point f = s.food();
        for (const auto& p : s.body()) CHECK(!(p == f));
        CHECK(f.x >= 0 && f.x < 6 && f.y == 0);
    }
}

// ---------------------------------------------------------------- scores
TEST(score_store_keeps_the_maximum) {
    ScoreStore db(":memory:");
    CHECK(db.highScore("snake") == 0);
    CHECK(db.submit("snake", 5));
    CHECK(!db.submit("snake", 3));
    CHECK(db.highScore("snake") == 5);
    CHECK(db.submit("snake", 9) && db.highScore("snake") == 9);
    CHECK(db.highScore("maze") == 0);
}

TEST(score_store_persists_and_handles_quotes) {
    const auto path = std::filesystem::temp_directory_path() / "arcade_test_scores.db";
    std::filesystem::remove(path);
    {
        ScoreStore db(path.string());
        db.submit("o'neil; DROP TABLE scores;--", 7);
    }
    ScoreStore again(path.string());
    CHECK(again.highScore("o'neil; DROP TABLE scores;--") == 7);
    std::filesystem::remove(path);
}

TEST(score_store_reports_open_failure) {
    bool threw = false;
    try {
        ScoreStore db("/nonexistent-dir/for/sure/scores.db");
    } catch (const std::runtime_error&) {
        threw = true;
    }
    CHECK(threw);
}

// ---------------------------------------------------------------- menu and fonts
TEST(menu_input_parsing) {
    CHECK(parseMenuChoice("1") == 1);
    CHECK(parseMenuChoice("  4  ") == 4);
    CHECK(!parseMenuChoice("abc"));
    CHECK(!parseMenuChoice(""));
    CHECK(!parseMenuChoice("5"));
    CHECK(!parseMenuChoice("0"));
    CHECK(!parseMenuChoice("1x"));
}

TEST(font_override_comes_first) {
#ifdef _WIN32
    _putenv_s("ARCADE_FONT", "custom.ttf");
#else
    setenv("ARCADE_FONT", "custom.ttf", 1);
#endif
    const auto list = fontCandidates();
    CHECK(!list.empty() && list.front() == "custom.ttf");
    CHECK(list.size() > 2 && list[1] == "arial.ttf");
}

int main() {
    for (const auto& [name, fn] : registry()) {
        const int before = failures;
        fn();
        std::cout << (failures == before ? "[ OK ] " : "[FAIL] ") << name << "\n";
    }
    std::cout << registry().size() << " tests, " << failures << " failed checks\n";
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
