#include "arcade/score_store.hpp"

#include <sqlite3.h>

#include <stdexcept>

namespace arcade {

namespace {

struct Statement {
    sqlite3_stmt* stmt = nullptr;
    Statement(sqlite3* db, const char* sql) {
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
            throw std::runtime_error(std::string("SQLite prepare failed: ") + sqlite3_errmsg(db));
    }
    ~Statement() { sqlite3_finalize(stmt); }
    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;
};

}  // namespace

ScoreStore::ScoreStore(const std::string& path) {
    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
        const std::string msg = db_ ? sqlite3_errmsg(db_) : "out of memory";
        sqlite3_close(db_);  // sqlite3_open allocates a handle even on failure
        db_ = nullptr;
        throw std::runtime_error("cannot open score database '" + path + "': " + msg);
    }
    char* err = nullptr;
    if (sqlite3_exec(db_, "CREATE TABLE IF NOT EXISTS scores (game TEXT PRIMARY KEY, highscore INTEGER NOT NULL);",
                     nullptr, nullptr, &err) != SQLITE_OK) {
        const std::string msg = err ? err : "unknown error";
        sqlite3_free(err);
        sqlite3_close(db_);
        db_ = nullptr;
        throw std::runtime_error("cannot initialise score database: " + msg);
    }
}

ScoreStore::~ScoreStore() { sqlite3_close(db_); }

int ScoreStore::highScore(const std::string& game) const {
    Statement s(db_, "SELECT highscore FROM scores WHERE game = ?;");
    sqlite3_bind_text(s.stmt, 1, game.c_str(), -1, SQLITE_TRANSIENT);
    return sqlite3_step(s.stmt) == SQLITE_ROW ? sqlite3_column_int(s.stmt, 0) : 0;
}

bool ScoreStore::submit(const std::string& game, int score) {
    // One statement: insert, or raise the stored score only if the new one is higher.
    Statement s(db_,
                "INSERT INTO scores (game, highscore) VALUES (?1, ?2) "
                "ON CONFLICT(game) DO UPDATE SET highscore = excluded.highscore "
                "WHERE excluded.highscore > scores.highscore;");
    sqlite3_bind_text(s.stmt, 1, game.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(s.stmt, 2, score);
    if (sqlite3_step(s.stmt) != SQLITE_DONE)
        throw std::runtime_error(std::string("cannot save score: ") + sqlite3_errmsg(db_));
    return sqlite3_changes(db_) > 0;
}

}  // namespace arcade
