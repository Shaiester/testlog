#include "testlog/db/Statement.h"
#include "testlog/db/Database.h"

#include "sqlite3.h"

namespace testlog {

Statement::Statement(Database& db, const std::string& sql) {
    int rc = sqlite3_prepare_v2(db.handle(), sql.c_str(), -1, &stmt_, nullptr);
    if (rc != SQLITE_OK) {
        std::string msg = "Failed to prepare statement: ";
        msg += sqlite3_errmsg(db.handle());
        throw DatabaseError(msg);
    }
}

Statement::~Statement() {
    if (stmt_) {
        sqlite3_finalize(stmt_);
    }
}

Statement::Statement(Statement&& other) noexcept : stmt_(other.stmt_) {
    other.stmt_ = nullptr;
}

Statement& Statement::operator=(Statement&& other) noexcept {
    if (this != &other) {
        if (stmt_) {
            sqlite3_finalize(stmt_);
        }
        stmt_ = other.stmt_;
        other.stmt_ = nullptr;
    }
    return *this;
}

void Statement::bind(int index, int value) {
    if (sqlite3_bind_int(stmt_, index, value) != SQLITE_OK) {
        throw DatabaseError("Failed to bind int at index " + std::to_string(index));
    }
}

void Statement::bind(int index, int64_t value) {
    if (sqlite3_bind_int64(stmt_, index, value) != SQLITE_OK) {
        throw DatabaseError("Failed to bind int64 at index " + std::to_string(index));
    }
}

void Statement::bind(int index, const std::string& value) {
    if (sqlite3_bind_text(stmt_, index, value.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {
        throw DatabaseError("Failed to bind text at index " + std::to_string(index));
    }
}

void Statement::bind_null(int index) {
    if (sqlite3_bind_null(stmt_, index) != SQLITE_OK) {
        throw DatabaseError("Failed to bind null at index " + std::to_string(index));
    }
}

bool Statement::step() {
    int rc = sqlite3_step(stmt_);
    if (rc == SQLITE_ROW) {
        return true;
    }
    if (rc == SQLITE_DONE) {
        return false;
    }
    throw DatabaseError(std::string("Step failed: ") + sqlite3_errstr(rc));
}

int Statement::column_int(int index) {
    return sqlite3_column_int(stmt_, index);
}

int64_t Statement::column_int64(int index) {
    return sqlite3_column_int64(stmt_, index);
}

std::string Statement::column_text(int index) {
    const unsigned char* text = sqlite3_column_text(stmt_, index);
    if (!text) {
        return std::string();
    }
    return std::string(reinterpret_cast<const char*>(text));
}

bool Statement::column_is_null(int index) {
    return sqlite3_column_type(stmt_, index) == SQLITE_NULL;
}

void Statement::reset() {
    sqlite3_reset(stmt_);
    sqlite3_clear_bindings(stmt_);
}

}  // namespace testlog
