#include "testlog/commands/Commands.h"
#include "testlog/cli/Args.h"
#include "testlog/db/Database.h"
#include "testlog/db/RunRepository.h"

#include <iostream>
#include <iomanip>
#include <string>

namespace testlog {

int cmd_run_list(const std::string& db_path, const std::vector<std::string>& args) {
    std::optional<int64_t> build_filter;
    if (auto build_flag = get_flag(args, "--build")) {
        try {
            build_filter = std::stoll(*build_flag);
        } catch (const std::exception&) {
            std::cerr << "Error: --build must be an integer id (got '" << *build_flag << "')\n";
            return 1;
        }
    }

    Database db(db_path);
    RunRepository runs(db);

    auto summaries = runs.list_summaries(build_filter);

    if (summaries.empty()) {
        if (build_filter) {
            std::cout << "No runs logged for build #" << *build_filter << ".\n";
        } else {
            std::cout << "No runs logged yet.\n";
        }
        return 0;
    }

    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(6)  << "BUILD"
              << std::setw(15) << "VERSION"
              << std::setw(13) << "TARGET"
              << std::setw(14) << "SUITE"
              << std::setw(12) << "TESTER"
              << "STARTED\n";

    for (const auto& s : summaries) {
        std::cout << std::left
                  << std::setw(5)  << s.id
                  << std::setw(6)  << s.build_id
                  << std::setw(15) << s.build_version
                  << std::setw(13) << s.build_target
                  << std::setw(14) << s.suite_name
                  << std::setw(12) << s.tester
                  << s.started_at << "\n";
    }
    return 0;
}

}  // namespace testlog
