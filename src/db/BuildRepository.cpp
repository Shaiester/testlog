#include "testlog/db/BuildRepository.h"
#include "testlog/db/Database.h"
#include "testlog/db/Statement.h"

#include "sqlite3.h"

namespace testlog {

BuildRepository::BuildRepository(Database& db) : db_(db) {}

Build BuildRepository::insert(const Build& build) {
    Statement stmt(db_,
        "INSERT INTO builds (version, target, notes) "
        "VALUES (?, ?, ?);");
    stmt.bind(1, build.version);
    stmt.bind(2, build.target);
    if (build.notes.empty()) {
        stmt.bind_null(3);
    } else {
        stmt.bind(3, build.notes);
    }
    stmt.step();

    Build inserted = build;
    inserted.id = sqlite3_last_insert_rowid(db_.handle());

    auto fetched = find_by_id(inserted.id);
    if (fetched.has_value()) {
        inserted.created_at = fetched->created_at;
    }
    return inserted;
}

std::vector<Build> BuildRepository::list_all() {
    Statement stmt(db_,
        "SELECT id, version, target, notes, created_at "
        "FROM builds "
        "ORDER BY created_at DESC;");

    std::vector<Build> results;
    while (stmt.step()) {
        Build b;
        b.id         = stmt.column_int64(0);
        b.version    = stmt.column_text(1);
        b.target     = stmt.column_text(2);
        b.notes      = stmt.column_is_null(3) ? "" : stmt.column_text(3);
        b.created_at = stmt.column_text(4);
        results.push_back(b);
    }
    return results;
}

std::optional<Build> BuildRepository::find_by_id(int64_t id) {
    Statement stmt(db_,
        "SELECT id, version, target, notes, created_at "
        "FROM builds WHERE id = ?;");
    stmt.bind(1, id);

    if (!stmt.step()) {
        return std::nullopt;
    }

    Build b;
    b.id         = stmt.column_int64(0);
    b.version    = stmt.column_text(1);
    b.target     = stmt.column_text(2);
    b.notes      = stmt.column_is_null(3) ? "" : stmt.column_text(3);
    b.created_at = stmt.column_text(4);
    return b;
}

}  // namespace testlog
