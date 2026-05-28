#pragma once

#include "testlog/domain/Models.h"

#include <vector>
#include <optional>

namespace testlog {

class Database;

class BuildRepository {
public:
    explicit BuildRepository(Database& db);

    // Insert a new build. The struct's id field is ignored on input;
    // the assigned rowid is returned and also written back into the returned copy.
    Build insert(const Build& build);

    // Return all builds, newest first.
    std::vector<Build> list_all();

    // Look up one build by id. Returns nullopt if not found.
    std::optional<Build> find_by_id(int64_t id);

private:
    Database& db_;
};

}  // namespace testlog
