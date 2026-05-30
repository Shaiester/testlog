#include "testlog/commands/Commands.h"
#include "testlog/cli/Args.h"
#include "testlog/db/Database.h"
#include "testlog/db/RunRepository.h"
#include "testlog/db/ResultRepository.h"
#include "testlog/domain/Models.h"

#include <iostream>
#include <string>

namespace testlog {

int cmd_result_add(const std::string& db_path, const std::vector<std::string>& args) {
    auto run_flag  = get_flag(args, "--run");
    auto test_name = get_flag(args, "--test");
    auto status    = get_flag(args, "--status");
    auto duration  = get_flag(args, "--duration");
    auto message   = get_flag(args, "--message");

    if (!run_flag || !test_name || !status) {
        std::cerr << "Usage: testlog result add --run <id> --test <name> "
                     "--status <pass|fail|skip> [--duration <ms>] [--message <m>]\n";
        return 1;
    }

    if (*status != "pass" && *status != "fail" && *status != "skip") {
        std::cerr << "Error: --status must be one of: pass, fail, skip (got '"
                  << *status << "')\n";
        return 1;
    }

    int64_t run_id = 0;
    try {
        run_id = std::stoll(*run_flag);
    } catch (const std::exception&) {
        std::cerr << "Error: --run must be an integer id (got '" << *run_flag << "')\n";
        return 1;
    }

    int64_t duration_ms = 0;
    if (duration) {
        try {
            duration_ms = std::stoll(*duration);
        } catch (const std::exception&) {
            std::cerr << "Error: --duration must be an integer (got '" << *duration << "')\n";
            return 1;
        }
    }

    Database db(db_path);
    RunRepository    runs(db);
    ResultRepository results(db);

    if (!runs.find_by_id(run_id).has_value()) {
        std::cerr << "Error: no run with id " << run_id
                  << " (use 'testlog run add ...' to create one)\n";
        return 1;
    }

    TestResult r;
    r.run_id      = run_id;
    r.test_name   = *test_name;
    r.status      = *status;
    r.duration_ms = duration_ms;
    r.message     = message.value_or("");

    TestResult inserted = results.insert(r);

    std::cout << "Logged result #" << inserted.id
              << ": " << inserted.test_name
              << " [" << inserted.status << "]"
              << " in run #" << run_id;
    if (inserted.duration_ms > 0) {
        std::cout << " (" << inserted.duration_ms << "ms)";
    }
    std::cout << "\n";
    return 0;
}

}  // namespace testlog
