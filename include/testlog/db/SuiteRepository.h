#pragma once

#include "testlog/domain/Models.h"

#include <optional>
#include <cstdint>
#include <string>

namespace testlog {

class Database;

class SuiteRepository {
public:
    explicit SuiteRepository(Database& db);

    // Look up a suite by its name. Returns nullopt if not found.
    std::optional<TestSuite> find_by_name(const std::string& name);

    // Get the id for a suite name, creating it if it doesn't exist.
    // This is the upsert: callers don't care whether it's new or existing.
    int64_t get_or_create_id(const std::string& name);

private:
    Database& db_;
};

}  // namespace testlog
