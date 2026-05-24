#pragma once

#include <string>
#include <stdexcept>

struct sqlite3;  // forward declaration

namespace testlog {

class DatabaseError : public std::runtime_error {
public:
    explicit DatabaseError(const std::string& msg)
        : std::runtime_error(msg) {}
};

class Database {
public:
    explicit Database(const std::string& path);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    Database(Database&& other) noexcept;
    Database& operator=(Database&& other) noexcept;

    sqlite3* handle() const { return db_; }

    void execute(const std::string& sql);

private:
    sqlite3* db_ = nullptr;
};

}  // namespace testlog
