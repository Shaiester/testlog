#include "testlog/commands/Commands.h"
#include "testlog/db/Database.h"
#include "testlog/db/Statement.h"
#include "testlog/db/RunRepository.h"
#include "testlog/db/ResultRepository.h"
#include "testlog/domain/Models.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <map>

namespace testlog {

namespace {

// Fetch pass/fail/skip counts for a single run using a GROUP BY aggregate.
std::map<std::string, int64_t> fetch_status_counts(Database& db, int64_t run_id) {
    Statement stmt(db,
        "SELECT status, COUNT(*) FROM test_results "
        "WHERE run_id = ? "
        "GROUP BY status;");
    stmt.bind(1, run_id);

    std::map<std::string, int64_t> counts;
    while (stmt.step()) {
        counts[stmt.column_text(0)] = stmt.column_int64(1);
    }
    return counts;
}

}  // namespace

int cmd_run_show(const std::string& db_path, const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cerr << "Usage: testlog run show <run-id>\n";
        return 1;
    }

    int64_t run_id = 0;
    try {
        run_id = std::stoll(args[0]);
    } catch (const std::exception&) {
        std::cerr << "Error: run id must be an integer (got '" << args[0] << "')\n";
        return 1;
    }

    Database db(db_path);
    RunRepository    runs(db);
    ResultRepository results(db);

    auto summary = runs.find_summary_by_id(run_id);
    if (!summary) {
        std::cerr << "Error: no run with id " << run_id << "\n";
        return 1;
    }

    // Header block
    std::cout << "Run #"      << summary->id << "\n";
    std::cout << "  Build:   #" << summary->build_id
              << "  " << summary->build_version
              << " on "       << summary->build_target << "\n";
    std::cout << "  Suite:   " << summary->suite_name  << "\n";
    std::cout << "  Tester:  " << summary->tester      << "\n";
    std::cout << "  Started: " << summary->started_at  << "\n\n";

    // Results table
    auto rows = results.list_by_run(run_id);
    if (rows.empty()) {
        std::cout << "No results logged for this run yet.\n";
        return 0;
    }

    std::cout << std::left
              << std::setw(8)  << "STATUS"
              << std::setw(35) << "TEST"
              << std::setw(10) << "DURATION"
              << "MESSAGE\n";

    for (const auto& r : rows) {
        std::string duration = (r.duration_ms > 0)
            ? std::to_string(r.duration_ms) + "ms"
            : "-";
        std::cout << std::left
                  << std::setw(8)  << r.status
                  << std::setw(35) << r.test_name
                  << std::setw(10) << duration
                  << r.message << "\n";
    }

    // Summary line via GROUP BY aggregate
    auto counts = fetch_status_counts(db, run_id);
    int64_t pass = counts.count("pass") ? counts["pass"] : 0;
    int64_t fail = counts.count("fail") ? counts["fail"] : 0;
    int64_t skip = counts.count("skip") ? counts["skip"] : 0;
    int64_t total = pass + fail + skip;

    std::cout << "\nSummary: " << total << " total, "
              << pass << " pass, "
              << fail << " fail, "
              << skip << " skip\n";

    return 0;
}

}  // namespace testlog
