#include "testlog/commands/Commands.h"
#include "testlog/cli/Args.h"
#include "testlog/db/Database.h"
#include "testlog/db/BuildRepository.h"
#include "testlog/domain/Models.h"

#include <iostream>

namespace testlog {

int cmd_build_add(const std::string& db_path, const std::vector<std::string>& args) {
    auto version = get_flag(args, "--version");
    auto target  = get_flag(args, "--target");
    auto notes   = get_flag(args, "--notes");

    if (!version || !target) {
        std::cerr << "Usage: testlog build add --version <v> --target <hw> [--notes <n>]\n";
        return 1;
    }

    Database db(db_path);
    BuildRepository repo(db);

    Build b;
    b.version = *version;
    b.target  = *target;
    b.notes   = notes.value_or("");

    Build inserted = repo.insert(b);

    std::cout << "Added build #" << inserted.id
              << ": " << inserted.version
              << " on " << inserted.target
              << " (" << inserted.created_at << ")\n";
    return 0;
}

}  // namespace testlog
