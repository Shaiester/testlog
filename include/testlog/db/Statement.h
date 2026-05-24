#pragma once

#include <string>
#include <cstdint>

struct sqlite3_stmt;

namespace testlog {

class Database;

class Statement {
public:
    Statement(Database& db, const std::string& sql);
    ~Statement();

    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    Statement(Statement&& other) noexcept;
    Statement& operator=(Statement&& other) noexcept;

    void bind(int index, int value);
    void bind(int index, int64_t value);
    void bind(int index, const std::string& value);
    void bind_null(int index);

    bool step();

    int        column_int(int index);
    int64_t    column_int64(int index);
    std::string column_text(int index);
    bool       column_is_null(int index);

    void reset();

private:
    sqlite3_stmt* stmt_ = nullptr;
};

}  // namespace testlog
