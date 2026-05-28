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
    std::cout << "  init        Create the database and schema\n\n";
    std::cout << "Global options:\n";
    std::cout << "  --db <path> Database file to use (default: testlog.db)\n";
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
