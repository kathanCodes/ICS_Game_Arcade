#pragma once

#include <string>

struct sqlite3;

namespace arcade {

/// High scores in SQLite: one row per game. Throws std::runtime_error if the database cannot
/// be opened or initialised, instead of carrying on with an unusable handle.
class ScoreStore {
public:
    explicit ScoreStore(const std::string& path = "highscores.db");
    ~ScoreStore();
    ScoreStore(const ScoreStore&) = delete;
    ScoreStore& operator=(const ScoreStore&) = delete;

    int highScore(const std::string& game) const;
    /// Records a score atomically; returns true if it is a new high score.
    bool submit(const std::string& game, int score);

private:
    sqlite3* db_ = nullptr;
};

}  // namespace arcade
