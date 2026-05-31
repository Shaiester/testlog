#include "testlog/commands/Commands.h"
#include "testlog/cli/Args.h"
#include "testlog/db/Database.h"
#include "testlog/db/Statement.h"
#include "testlog/db/BuildRepository.h"

#include <iostream>
#include <iomanip>
#include <map>
#include <string>

namespace testlog {

namespace {

int64_t fetch_run_count(Database& db, int64_t build_id) {
    Statement stmt(db,
        "SELECT COUNT(*) FROM test_runs WHERE build_id = ?;");
    stmt.bind(1, build_id);
    stmt.step();  // a single-row aggregate always returns one row
    return stmt.column_int64(0);
}

std::map<std::string, int64_t> fetch_result_counts_for_build(Database& db, int64_t build_id) {
    Statement stmt(db,
        "SELECT res.status, COUNT(*) "
        "FROM test_results res "
        "INNER JOIN test_runs r ON res.run_id = r.id "
        "WHERE r.build_id = ? "
        "GROUP BY res.status;");
    stmt.bind(1, build_id);

    std::map<std::string, int64_t> counts;
    while (stmt.step()) {
        counts[stmt.column_text(0)] = stmt.column_int64(1);
    }
    return counts;
}

void print_percentage(int64_t value, int64_t total) {
    if (total == 0) {
        std::cout << " (-)";
        return;
    }
    double pct = (100.0 * value) / total;
    std::cout << " (" << std::fixed << std::setprecision(1) << pct << "%)";
}

}  // namespace

int cmd_stats(const std::string& db_path, const std::vector<std::string>& args) {
    auto build_flag = get_flag(args, "--build");
    if (!build_flag) {
        std::cerr << "Usage: testlog stats --build <id>\n";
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

    auto build = builds.find_by_id(build_id);
    if (!build) {
        std::cerr << "Error: no build with id " << build_id << "\n";
        return 1;
    }

    int64_t run_count = fetch_run_count(db, build_id);
    auto counts = fetch_result_counts_for_build(db, build_id);

    int64_t pass = counts.count("pass") ? counts["pass"] : 0;
    int64_t fail = counts.count("fail") ? counts["fail"] : 0;
    int64_t skip = counts.count("skip") ? counts["skip"] : 0;
    int64_t total = pass + fail + skip;

    std::cout << "Stats for build #" << build->id
              << " (" << build->version << " on " << build->target << "):\n";
    std::cout << "  Runs:    " << run_count << "\n";
    std::cout << "  Total:   " << total << " results\n";
    std::cout << "  Pass:    " << pass; print_percentage(pass, total); std::cout << "\n";
    std::cout << "  Fail:    " << fail; print_percentage(fail, total); std::cout << "\n";
    std::cout << "  Skip:    " << skip; print_percentage(skip, total); std::cout << "\n";

    return 0;
}

}  // namespace testlog
