#include <iostream>
#include "testlog/db/Database.h"

int main() {
    try {
        testlog::Database db("testlog.db");
        db.execute("CREATE TABLE IF NOT EXISTS smoke_test (id INTEGER PRIMARY KEY);");
        std::cout << "Database opened, foreign keys on, table created OK.\n";
    } catch (const testlog::DatabaseError& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
