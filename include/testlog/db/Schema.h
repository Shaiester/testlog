#pragma once

namespace testlog {

inline const char* kSchemaSQL = R"SQL(
CREATE TABLE IF NOT EXISTS builds (
    id          INTEGER PRIMARY KEY,
    version     TEXT NOT NULL,
    target      TEXT NOT NULL,
    notes       TEXT,
    created_at  TEXT NOT NULL DEFAULT (strftime('%Y-%m-%dT%H:%M:%fZ', 'now')),
    UNIQUE (version, target)
);

CREATE TABLE IF NOT EXISTS test_suites (
    id          INTEGER PRIMARY KEY,
    name        TEXT NOT NULL UNIQUE,
    description TEXT
);

CREATE TABLE IF NOT EXISTS test_runs (
    id          INTEGER PRIMARY KEY,
    build_id    INTEGER NOT NULL REFERENCES builds(id)      ON DELETE RESTRICT,
    suite_id    INTEGER NOT NULL REFERENCES test_suites(id) ON DELETE RESTRICT,
    tester      TEXT NOT NULL,
    started_at  TEXT NOT NULL DEFAULT (strftime('%Y-%m-%dT%H:%M:%fZ', 'now')),
    ended_at    TEXT
);

CREATE TABLE IF NOT EXISTS test_results (
    id          INTEGER PRIMARY KEY,
    run_id      INTEGER NOT NULL REFERENCES test_runs(id) ON DELETE CASCADE,
    test_name   TEXT NOT NULL,
    status      TEXT NOT NULL CHECK (status IN ('pass', 'fail', 'skip')),
    duration_ms INTEGER,
    message     TEXT
);

CREATE INDEX IF NOT EXISTS idx_runs_build     ON test_runs(build_id);
CREATE INDEX IF NOT EXISTS idx_runs_started   ON test_runs(started_at);
CREATE INDEX IF NOT EXISTS idx_results_run    ON test_results(run_id);
CREATE INDEX IF NOT EXISTS idx_results_status ON test_results(status);
)SQL";

}  // namespace testlog
