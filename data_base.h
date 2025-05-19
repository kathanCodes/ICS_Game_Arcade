#ifndef DATA_BASE_H
#define DATA_BASE_H

#include <sqlite3.h>
#include <string>
#include <iostream>

class DBManager {
public:
    DBManager(const std::string& filename = "highscores.db") {
        if (sqlite3_open(filename.c_str(), &db) != SQLITE_OK) {
            std::cerr << "Can't open database: " << sqlite3_errmsg(db) << "\n";
        }
        initialize();
    }

    ~DBManager() {
        sqlite3_close(db);
    }

    void updateHighScore(const std::string& game, int score) {
        int current = getHighScore(game);
        if (score > current) {
            std::string sql = "REPLACE INTO scores (game, highscore) VALUES (?, ?);";
            sqlite3_stmt* stmt;
            if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
                sqlite3_bind_text(stmt, 1, game.c_str(), -1, SQLITE_STATIC);
                sqlite3_bind_int(stmt, 2, score);
                sqlite3_step(stmt);
                sqlite3_finalize(stmt);
            }
        }
    }

    int getHighScore(const std::string& game) {
        std::string sql = "SELECT highscore FROM scores WHERE game=?;";
        sqlite3_stmt* stmt;
        int score = 0;

        if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, game.c_str(), -1, SQLITE_STATIC);
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                score = sqlite3_column_int(stmt, 0);
            }
            sqlite3_finalize(stmt);
        }

        return score;
    }

private:
    sqlite3* db;

    void initialize() {
        const char* sql = "CREATE TABLE IF NOT EXISTS scores ("
                          "game TEXT PRIMARY KEY, "
                          "highscore INTEGER);";
        if (sqlite3_exec(db, sql, nullptr, nullptr, nullptr) != SQLITE_OK) {
            std::cerr << "Failed to create table.\n";
        }
    }
};

#endif // DATA_BASE_H
