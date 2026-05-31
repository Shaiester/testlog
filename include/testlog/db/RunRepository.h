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

    TestRun insert(const TestRun& run);
    std::vector<TestRun> list_all(std::optional<int64_t> build_id = std::nullopt);
    std::optional<TestRun> find_by_id(int64_t id);

    std::vector<RunSummary> list_summaries(std::optional<int64_t> build_id = std::nullopt);

    // Joined view for a single run by id. Returns nullopt if not found.
    std::optional<RunSummary> find_summary_by_id(int64_t id);

private:
    Database& db_;
};

}  // namespace testlog
