#pragma once

#include "testlog/domain/Models.h"

#include <vector>
#include <optional>
#include <cstdint>

namespace testlog {

class Database;

class RunRepository {
public:
    explicit RunRepository(Database& db);

    // Insert a new run. The struct's id is ignored on input; the assigned
    // rowid is returned in the result, along with the server-generated started_at.
    TestRun insert(const TestRun& run);

    // Return all runs, newest first. Optionally filter by build id.
    std::vector<TestRun> list_all(std::optional<int64_t> build_id = std::nullopt);

    // Look up one run by id. Returns nullopt if not found.
    std::optional<TestRun> find_by_id(int64_t id);

private:
    Database& db_;
};

}  // namespace testlog
