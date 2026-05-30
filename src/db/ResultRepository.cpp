#include "testlog/db/ResultRepository.h"
#include "testlog/db/Database.h"
#include "testlog/db/Statement.h"

#include "sqlite3.h"

namespace testlog {

ResultRepository::ResultRepository(Database& db) : db_(db) {}

TestResult ResultRepository::insert(const TestResult& result) {
    Statement stmt(db_,
        "INSERT INTO test_results (run_id, test_name, status, duration_ms, message) "
        "VALUES (?, ?, ?, ?, ?);");
    stmt.bind(1, result.run_id);
    stmt.bind(2, result.test_name);
    stmt.bind(3, result.status);

    if (result.duration_ms > 0) {
        stmt.bind(4, result.duration_ms);
    } else {
        stmt.bind_null(4);
    }

    if (result.message.empty()) {
        stmt.bind_null(5);
    } else {
        stmt.bind(5, result.message);
    }

    stmt.step();

    TestResult inserted = result;
    inserted.id = sqlite3_last_insert_rowid(db_.handle());
    return inserted;
}

std::vector<TestResult> ResultRepository::list_by_run(int64_t run_id) {
    Statement stmt(db_,
        "SELECT id, run_id, test_name, status, duration_ms, message "
        "FROM test_results "
        "WHERE run_id = ? "
        "ORDER BY id ASC;");
    stmt.bind(1, run_id);

    std::vector<TestResult> results;
    while (stmt.step()) {
        TestResult r;
        r.id          = stmt.column_int64(0);
        r.run_id      = stmt.column_int64(1);
        r.test_name   = stmt.column_text(2);
        r.status      = stmt.column_text(3);
        r.duration_ms = stmt.column_is_null(4) ? 0 : stmt.column_int64(4);
        r.message     = stmt.column_is_null(5) ? "" : stmt.column_text(5);
        results.push_back(r);
    }
    return results;
}

}  // namespace testlog
