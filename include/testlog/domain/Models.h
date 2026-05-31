#pragma once

#include <string>
#include <cstdint>

namespace testlog {

struct Build {
    int64_t     id = 0;
    std::string version;
    std::string target;
    std::string notes;
    std::string created_at;
};

struct TestSuite {
    int64_t     id = 0;
    std::string name;
    std::string description;
};

struct TestRun {
    int64_t     id = 0;
    int64_t     build_id = 0;
    int64_t     suite_id = 0;
    std::string tester;
    std::string started_at;
    std::string ended_at;
};

struct TestResult {
    int64_t     id = 0;
    int64_t     run_id = 0;
    std::string test_name;
    std::string status;
    int64_t     duration_ms = 0;
    std::string message;
};

// A flattened view of a run together with its build and suite,
// for list and show commands that need all three at once.
struct RunSummary {
    int64_t     id = 0;
    int64_t     build_id = 0;
    std::string build_version;
    std::string build_target;
    std::string suite_name;
    std::string tester;
    std::string started_at;
};

}  // namespace testlog
