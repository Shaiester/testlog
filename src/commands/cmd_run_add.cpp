#include "testlog/commands/Commands.h"
#include "testlog/cli/Args.h"
#include "testlog/db/Database.h"
#include "testlog/db/BuildRepository.h"
#include "testlog/db/SuiteRepository.h"
#include "testlog/db/RunRepository.h"
#include "testlog/domain/Models.h"

#include <iostream>
#include <string>

namespace testlog {

int cmd_run_add(const std::string& db_path, const std::vector<std::string>& args) {
    auto build_flag = get_flag(args, "--build");
    auto suite      = get_flag(args, "--suite");
    auto tester     = get_flag(args, "--tester");

    if (!build_flag || !suite || !tester) {
        std::cerr << "Usage: testlog run add --build <id> --suite <name> --tester <name>\n";
        return 1;
    }

    int64_t build_id = 0;
    try {
        build_id = std::stoll(*build_flag);
    } catch (const std::exception&) {
        std::cerr << "Error: --build must be an integer id (got '" << *build_flag << "')\n";
        return 1;
    }

    Database db(db_path);
    BuildRepository builds(db);
    SuiteRepository suites(db);
    RunRepository   runs(db);

    if (!builds.find_by_id(build_id).has_value()) {
        std::cerr << "Error: no build with id " << build_id
                  << " (use 'testlog build list' to see available builds)\n";
        return 1;
    }

    int64_t suite_id = suites.get_or_create_id(*suite);

    TestRun r;
    r.build_id = build_id;
    r.suite_id = suite_id;
    r.tester   = *tester;

    TestRun inserted = runs.insert(r);

    std::cout << "Started run #" << inserted.id
              << ": suite '" << *suite << "'"
              << " against build #" << build_id
              << " by " << inserted.tester
              << " at " << inserted.started_at << "\n";
    return 0;
}

}  // namespace testlog
