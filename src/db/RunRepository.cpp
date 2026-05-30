#include "testlog/db/RunRepository.h"
#include "testlog/db/Database.h"
#include "testlog/db/Statement.h"

#include "sqlite3.h"

namespace testlog {

RunRepository::RunRepository(Database& db) : db_(db) {}

TestRun RunRepository::insert(const TestRun& run) {
    Statement stmt(db_,
        "INSERT INTO test_runs (build_id, suite_id, tester) "
        "VALUES (?, ?, ?);");
    stmt.bind(1, run.build_id);
    stmt.bind(2, run.suite_id);
    stmt.bind(3, run.tester);
    stmt.step();

    TestRun inserted = run;
    inserted.id = sqlite3_last_insert_rowid(db_.handle());

    auto fetched = find_by_id(inserted.id);
    if (fetched.has_value()) {
        inserted.started_at = fetched->started_at;
    }
    return inserted;
}

std::vector<TestRun> RunRepository::list_all(std::optional<int64_t> build_id) {
    std::string sql =
        "SELECT id, build_id, suite_id, tester, started_at, ended_at "
        "FROM test_runs ";
    if (build_id.has_value()) {
        sql += "WHERE build_id = ? ";
    }
    sql += "ORDER BY started_at DESC;";

    Statement stmt(db_, sql);
    if (build_id.has_value()) {
        stmt.bind(1, *build_id);
    }

    std::vector<TestRun> results;
    while (stmt.step()) {
        TestRun r;
        r.id         = stmt.column_int64(0);
        r.build_id   = stmt.column_int64(1);
        r.suite_id   = stmt.column_int64(2);
        r.tester     = stmt.column_text(3);
        r.started_at = stmt.column_text(4);
        r.ended_at   = stmt.column_is_null(5) ? "" : stmt.column_text(5);
        results.push_back(r);
    }
    return results;
}

std::optional<TestRun> RunRepository::find_by_id(int64_t id) {
    Statement stmt(db_,
        "SELECT id, build_id, suite_id, tester, started_at, ended_at "
        "FROM test_runs WHERE id = ?;");
    stmt.bind(1, id);

    if (!stmt.step()) {
        return std::nullopt;
    }

    TestRun r;
    r.id         = stmt.column_int64(0);
    r.build_id   = stmt.column_int64(1);
    r.suite_id   = stmt.column_int64(2);
    r.tester     = stmt.column_text(3);
    r.started_at = stmt.column_text(4);
    r.ended_at   = stmt.column_is_null(5) ? "" : stmt.column_text(5);
    return r;
}

}  // namespace testlog
