#include <iostream>
#include "sqlite3.h"

int main() {
    std::cout << "testlog — Embedded Test Result Logger\n";
    std::cout << "Linked against SQLite version: "
              << sqlite3_libversion() << "\n";
    return 0;
}
