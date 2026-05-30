#include "testlog/db/SuiteRepository.h"
#include "testlog/db/Database.h"
#include "testlog/db/Statement.h"

#include "sqlite3.h"

namespace testlog {

SuiteRepository::SuiteRepository(Database& db) : db_(db) {}

std::optional<TestSuite> SuiteRepository::find_by_name(const std::string& name) {
    Statement stmt(db_,
        "SELECT id, name, description "
        "FROM test_suites WHERE name = ?;");
    stmt.bind(1, name);

    if (!stmt.step()) {
        return std::nullopt;
    }

    TestSuite s;
    s.id          = stmt.column_int64(0);
    s.name        = stmt.column_text(1);
    s.description = stmt.column_is_null(2) ? "" : stmt.column_text(2);
    return s;
}

int64_t SuiteRepository::get_or_create_id(const std::string& name) {
    if (auto existing = find_by_name(name)) {
        return existing->id;
    }

    Statement insert(db_,
        "INSERT INTO test_suites (name) VALUES (?);");
    insert.bind(1, name);
    insert.step();

    return sqlite3_last_insert_rowid(db_.handle());
}

}  // namespace testlog
