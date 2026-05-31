# testlog

A command-line tool for logging and querying firmware regression test results, written in C++17 and backed by SQLite. Built as a portfolio project to demonstrate idiomatic modern C++, SQL fluency, and the kind of internal tooling that engineers actually build at embedded and defense-industry shops.

## Demo

```
$ testlog init
Initialized testlog database at 'testlog.db'.
$ testlog build add --version v1.2.0 --target STM32F407 --notes "sensor fusion baseline"
Added build #1: v1.2.0 on STM32F407 (2026-05-30T22:41:09.872Z)
$ testlog run add --build 1 --suite regression --tester bchen
Started run #1: suite 'regression' against build #1 by bchen at 2026-05-30T23:20:50.223Z
$ testlog result add --run 1 --test test_uart_baud_9600 --status pass --duration 12
Logged result #1: test_uart_baud_9600 [pass] in run #1 (12ms)
$ testlog run show 1
Run #1
  Build:   #1  v1.2.0 on STM32F407
  Suite:   regression
  Tester:  bchen
  Started: 2026-05-30T23:20:50.223Z
STATUS  TEST                               DURATION  MESSAGE
  pass    test_uart_baud_9600                12ms
  pass    test_watchdog_reset                87ms
  fail    test_spi_loopback                  45ms      expected ACK within 50ms, got timeout
  skip    test_i2c_temp_sensor               -         sensor not present on this board
  pass    test_adc_calibration               23ms
Summary: 5 total, 3 pass, 1 fail, 1 skip
$ testlog stats --build 1
Stats for build #1 (v1.2.0 on STM32F407):
  Runs:    2
  Total:   5 results
  Pass:    3 (60.0%)
  Fail:    1 (20.0%)
  Skip:    1 (20.0%)

```

## What this project demonstrates

I built testlog to exercise the skills I'd actually use writing C++ tooling in an embedded or defense context — the kind of internal tool an engineer, any firmware team might build to replace a results-tracking spreadsheet. Concretely, it demonstrates:

- **Modern C++17:** RAII for all resource management, deleted copy / explicit move semantics on resource-owning types, `std::optional` for fallible lookups, range-based for loops, raw string literals, structured bindings, namespace-private helpers.
- **SQLite C API integration without an ORM:** prepared statements compiled once and reused, type-specific parameter binding, explicit NULL handling on both bind and read paths, foreign-key enforcement enabled per connection, transactional safety guarantees.
- **Schema design:** four-table relational schema with non-nullable foreign keys, `CHECK` constraints to enforce status enums at the database layer, `UNIQUE` composites, intentional `ON DELETE RESTRICT` vs `CASCADE` choices, indexes on the columns actually queried.
- **SQL fluency:** parameterized queries throughout (no string concatenation of user input), multi-table `INNER JOIN`s for resolved foreign-key views, `GROUP BY` aggregation including over joined result sets.
- **Layered architecture:** a clear separation between the CLI dispatcher, command handlers, repository classes (one per entity), and the SQLite wrappers — each layer only knowing the layer below it.
- **Defense-in-depth validation:** CLI parses and validates input, command handlers verify referential integrity (e.g. "does this build exist?") for helpful error messages, and the database schema is the final backstop via foreign keys and CHECK constraints.
- **Typed exception handling:** SQLite return codes are translated into a `DatabaseError` exception hierarchy and caught at a single boundary in `main`, so command handlers stay focused on their domain logic.
- **Zero third-party dependencies beyond the database itself**, deliberately. SQLite is vendored as the official single-file amalgamation so the build is fully reproducible with no network access — a design choice that matches how secure or air-gapped build environments actually work.

## Build & run

The project targets Linux (developed on Ubuntu 24.04 / WSL2) and requires:

- C++17 compiler (GCC 7+ or Clang 5+)
- CMake 3.14+
- Standard build tools (`make`, `git`)

```bash
git clone https://github.com/Shaiester/testlog.git
cd testlog
cmake -B build
cmake --build build
./build/testlog init
./build/testlog --help
```

The first build compiles the SQLite amalgamation (~300k lines of C), which takes a few seconds. Subsequent builds compile only changed files.

## Commands

| Command | Purpose |
|---|---|
| `testlog init` | Create the database and schema (idempotent) |
| `testlog build add --version <v> --target <hw> [--notes <n>]` | Log a new firmware build |
| `testlog build list` | List all builds, newest first |
| `testlog run add --build <id> --suite <name> --tester <name>` | Start a test run; creates the suite on first use |
| `testlog run list [--build <id>]` | List runs, optionally filtered by build |
| `testlog run show <id>` | Show a run's full details, results, and pass/fail summary |
| `testlog result add --run <id> --test <name> --status <pass\|fail\|skip> [--duration <ms>] [--message <m>]` | Log a single test result |
| `testlog stats --build <id>` | Aggregate pass/fail/skip rollup across all runs of a build |

The global `--db <path>` option overrides the default database file (`testlog.db`).

## Architecture

```
┌──────────────────────────────────────────────────┐
│  main.cpp                                        │  CLI dispatcher, error boundary
├──────────────────────────────────────────────────┤
│  Command handlers (commands/cmd_*.cpp)           │  One file per command, ~50 lines each:
│                                                  │  parse flags → orchestrate repositories → format output
├──────────────────────────────────────────────────┤
│  Repository layer (db/*Repository.cpp)           │  Domain-typed CRUD per entity.
│  BuildRepository, SuiteRepository,               │  Speaks in Build, TestRun, TestResult structs.
│  RunRepository, ResultRepository                 │  All SQL lives here; no SQL in command handlers.
├──────────────────────────────────────────────────┤
│  RAII SQLite wrappers (db/Database, db/Statement)│  Database owns sqlite3*, Statement owns
│                                                  │  sqlite3_stmt*. Deleted copy, explicit move.
│                                                  │  Type-safe bind/column methods.
├──────────────────────────────────────────────────┤
│  sqlite3 (vendored, third_party/sqlite/)         │  The official SQLite amalgamation.
└──────────────────────────────────────────────────┘

```

The domain model lives in `include/testlog/domain/Models.h` — plain structs (`Build`, `TestSuite`, `TestRun`, `TestResult`, `RunSummary`) with no behavior. This keeps storage and application logic decoupled: command handlers manipulate `Build` objects without knowing about SQL, repositories translate between rows and structs.

## Design decisions

### SQLite over a client-server database

testlog is a single-user CLI tool. SQLite is the right fit because the database engine compiles directly into the binary and the entire database is a single file — no service to install, no daemon to manage, no network. A client-server database like PostgreSQL is the better choice when you have many concurrent writers, a database too large for one machine, or multiple applications sharing data over a network. None of those apply here. SQLite is also extremely common in embedded systems, which fits the project's domain.

### Vendored SQLite amalgamation, not a wrapper library

I committed the SQLite source directly into `third_party/sqlite/` rather than fetching it at build time, and used the raw C API rather than a C++ wrapper library like SQLiteCpp. Two reasons. First, vendoring means the build is fully reproducible without network access — the right default for secure environments. Second, using the C API directly meant I had to write the RAII wrappers myself, which is the more interesting and demonstrable engineering work; a wrapper library would have hidden it.

### Hand-rolled argument parser

I wrote the CLI dispatcher by hand rather than using a library like CLI11. For eight commands and a handful of flags, the parsing logic is genuinely simple (~80 lines), and writing it myself meant the dispatcher is part of the portfolio rather than configuration of someone else's library. For a production tool with dozens of commands, validation rules, and auto-generated help, CLI11 would be the right call — but the calculus flips when the goal is to demonstrate what you can build.

### Idempotent `init`, no migration system

The schema uses `CREATE TABLE IF NOT EXISTS` and `CREATE INDEX IF NOT EXISTS`, so `testlog init` is safe to run against an existing database. A real production tool with an evolving schema would need a migration system (versioned migrations applied in order, tracked in a `schema_versions` table). That's deliberately out of scope here; the schema is fixed at v1.

### Treating duration of 0 as "absent"

In the `test_results` table, `duration_ms` is nullable. The C++ side treats a zero `duration_ms` on input as "not provided" and binds NULL, distinguishing it from a real zero-duration test. The honest tradeoff: tests don't realistically finish in zero milliseconds, so this is safe, but a stricter design would use `std::optional<int64_t>` in the `TestResult` struct itself. For this scope, the simpler convention is the right pragmatic call.

### Application-layer validation alongside database constraints

Foreign keys and CHECK constraints in the schema enforce data integrity unconditionally — they're the backstop. But "constraint failed" is a poor error message for a user who passed a bad build id. So command handlers also validate referential integrity (`find_by_id` to check the build exists) and enum values (`--status` must be `pass`/`fail`/`skip`) before reaching the database, giving the user a specific, actionable message. The database constraint catches anything that slips through. Both layers do useful work.

## Limitations & possible extensions

testlog is scoped as a logging and query tool, not a test runner. It records outcomes; some upstream process (a test framework, a CI job, an engineer running tests on hardware) produces them. Natural extensions if I picked this up again:

- **CSV import** (`testlog import results.csv`) — the realistic bridge to real test frameworks, which typically emit results as CSV or JUnit XML.
- **JSON output** (`--format json` on read commands) — for piping into other tools.
- **Failure pattern queries** (`testlog failures --since <date>`) — "which tests fail most often" across many runs.
- **Schema migrations** — versioned, applied in order, tracked in the database.
- **Unit tests with GoogleTest** — currently the project relies on manual verification; tests would be the next deliverable.

## Project layout

```
testlog/
├── CMakeLists.txt
├── LICENSE
├── README.md
├── include/testlog/
│   ├── cli/Args.h
│   ├── commands/Commands.h
│   ├── db/
│   │   ├── Database.h         RAII wrapper around sqlite3*
│   │   ├── Statement.h        RAII wrapper around sqlite3_stmt*
│   │   ├── Schema.h           DDL for the four tables
│   │   ├── BuildRepository.h
│   │   ├── SuiteRepository.h
│   │   ├── RunRepository.h
│   │   └── ResultRepository.h
│   └── domain/Models.h        Plain-struct domain types
├── src/
│   ├── main.cpp               Entry point, dispatcher, error boundary
│   ├── cli/Args.cpp
│   ├── db/                    Repository and wrapper implementations
│   └── commands/              One file per CLI command
└── third_party/sqlite/        SQLite 3.45.1 amalgamation (public domain)

```

## Credits

SQLite is in the public domain and is bundled in `third_party/sqlite/`. The author's dedication is at the top of `sqlite3.h`.

## License

MIT — see [LICENSE](LICENSE) for details.
