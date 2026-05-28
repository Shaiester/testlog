#include "testlog/commands/Commands.h"
#include "testlog/db/Database.h"
#include "testlog/db/BuildRepository.h"

#include <iostream>
#include <iomanip>

namespace testlog {

int cmd_build_list(const std::string& db_path, const std::vector<std::string>& /*args*/) {
    Database db(db_path);
    BuildRepository repo(db);

    auto builds = repo.list_all();

    if (builds.empty()) {
        std::cout << "No builds logged yet.\n";
        return 0;
    }

    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(20) << "VERSION"
              << std::setw(15) << "TARGET"
              << "CREATED\n";

    for (const auto& b : builds) {
        std::cout << std::left
                  << std::setw(5)  << b.id
                  << std::setw(20) << b.version
                  << std::setw(15) << b.target
                  << b.created_at << "\n";
    }
    return 0;
}

}  // namespace testlog
