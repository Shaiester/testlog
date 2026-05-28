#include "testlog/commands/Commands.h"
#include "testlog/db/Database.h"
#include "testlog/db/Schema.h"

#include <iostream>

namespace testlog {

int cmd_init(const std::string& db_path, const std::vector<std::string>& /*args*/) {
    Database db(db_path);
    db.execute(kSchemaSQL);
    std::cout << "Initialized testlog database at '" << db_path << "'.\n";
    return 0;
}

}  // namespace testlog
