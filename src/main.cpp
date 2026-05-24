#include <iostream>
#include "testlog/db/Database.h"
#include "testlog/db/Statement.h"

int main() {
    try {
        testlog::Database db("testlog.db");
        db.execute(
            "CREATE TABLE IF NOT EXISTS demo ("
            "  id INTEGER PRIMARY KEY,"
            "  name TEXT NOT NULL,"
            "  score INTEGER"
            ");");

        // INSERT using bound parameters (injection-safe)
        {
            testlog::Statement insert(db, "INSERT INTO demo (name, score) VALUES (?, ?);");
            insert.bind(1, std::string("regression-suite"));
            insert.bind(2, 42);
            insert.step();  // returns false (no rows), executes the insert
        }

        // SELECT and read the row back
        {
            testlog::Statement query(db, "SELECT id, name, score FROM demo;");
            while (query.step()) {
                std::cout << "row: id=" << query.column_int(0)
                          << " name=" << query.column_text(1)
                          << " score=" << query.column_int(2) << "\n";
            }
        }

        std::cout << "Statement bind/step/column cycle works.\n";
    } catch (const testlog::DatabaseError& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
