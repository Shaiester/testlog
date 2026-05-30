#pragma once

#include "testlog/domain/Models.h"

#include <vector>
#include <optional>
#include <cstdint>

namespace testlog {

class Database;

class ResultRepository {
public:
    explicit ResultRepository(Database& db);

    // Insert a new result. The struct's id is ignored on input;
    // the assigned rowid is filled into the returned copy.
    TestResult insert(const TestResult& result);

    // All results for a given run, in insertion order.
    std::vector<TestResult> list_by_run(int64_t run_id);

private:
    Database& db_;
};

}  // namespace testlog
