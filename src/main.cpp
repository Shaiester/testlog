#include "testlog/commands/Commands.h"
#include "testlog/db/Database.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

const char* kDefaultDbPath = "testlog.db";

void print_usage() {
    std::cout << "testlog - Embedded Test Result Logger\n\n";
    std::cout << "Usage: testlog <command> [options]\n\n";
    std::cout << "Commands:\n";
    std::cout << "  init                 Create the database and schema\n";
    std::cout << "  build add  <opts>    Log a new firmware build\n";
    std::cout << "  build list           List all logged builds\n";
    std::cout << "  run add    <opts>    Start a new test run\n";
    std::cout << "  run list   [--build] List runs, optionally filtered by build id\n";
    std::cout << "  run show   <id>      Show full details of a single run\n";
    std::cout << "  result add <opts>    Log a single test result\n";
    std::cout << "  stats      --build   Pass/fail rollup for all runs of a build\n\n";
    std::cout << "Global options:\n";
    std::cout << "  --db <path>          Database file (default: testlog.db)\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);

    if (args.empty()) {
        print_usage();
        return 1;
    }

    std::string db_path = kDefaultDbPath;
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i] == "--db" && i + 1 < args.size()) {
            db_path = args[i + 1];
            args.erase(args.begin() + i, args.begin() + i + 2);
            break;
        }
    }

    if (args.empty()) {
        print_usage();
        return 1;
    }

    const std::string command = args[0];
    const std::vector<std::string> rest(args.begin() + 1, args.end());

    try {
        if (command == "init") {
            return testlog::cmd_init(db_path, rest);
        }
        if (command == "stats") {
            return testlog::cmd_stats(db_path, rest);
        }
        if (command == "build") {
            if (rest.empty()) {
                std::cerr << "Usage: testlog build <add|list> [options]\n";
                return 1;
            }
            const std::string subcommand = rest[0];
            const std::vector<std::string> subrest(rest.begin() + 1, rest.end());
            if (subcommand == "add")  return testlog::cmd_build_add (db_path, subrest);
            if (subcommand == "list") return testlog::cmd_build_list(db_path, subrest);
            std::cerr << "Unknown build subcommand: '" << subcommand << "'\n";
            return 1;
        }
        if (command == "run") {
            if (rest.empty()) {
                std::cerr << "Usage: testlog run <add|list|show> [options]\n";
                return 1;
            }
            const std::string subcommand = rest[0];
            const std::vector<std::string> subrest(rest.begin() + 1, rest.end());
            if (subcommand == "add")  return testlog::cmd_run_add (db_path, subrest);
            if (subcommand == "list") return testlog::cmd_run_list(db_path, subrest);
            if (subcommand == "show") return testlog::cmd_run_show(db_path, subrest);
            std::cerr << "Unknown run subcommand: '" << subcommand << "'\n";
            return 1;
        }
        if (command == "result") {
            if (rest.empty()) {
                std::cerr << "Usage: testlog result <add> [options]\n";
                return 1;
            }
            const std::string subcommand = rest[0];
            const std::vector<std::string> subrest(rest.begin() + 1, rest.end());
            if (subcommand == "add") return testlog::cmd_result_add(db_path, subrest);
            std::cerr << "Unknown result subcommand: '" << subcommand << "'\n";
            return 1;
        }
        if (command == "--help" || command == "-h" || command == "help") {
            print_usage();
            return 0;
        }

        std::cerr << "Unknown command: '" << command << "'\n\n";
        print_usage();
        return 1;
    } catch (const testlog::DatabaseError& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
