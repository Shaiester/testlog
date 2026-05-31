cmake_minimum_required(VERSION 3.14)
project(testlog VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(sqlite3 STATIC third_party/sqlite/sqlite3.c)
target_include_directories(sqlite3 PUBLIC third_party/sqlite)

add_executable(testlog
    src/main.cpp
    src/db/Database.cpp
    src/db/Statement.cpp
    src/db/BuildRepository.cpp
    src/db/SuiteRepository.cpp
    src/db/RunRepository.cpp
    src/db/ResultRepository.cpp
    src/cli/Args.cpp
    src/commands/cmd_init.cpp
    src/commands/cmd_build_add.cpp
    src/commands/cmd_build_list.cpp
    src/commands/cmd_run_add.cpp
    src/commands/cmd_run_list.cpp
    src/commands/cmd_run_show.cpp
    src/commands/cmd_result_add.cpp
    src/commands/cmd_stats.cpp
)
target_include_directories(testlog PRIVATE include)
target_link_libraries(testlog PRIVATE sqlite3)
target_compile_options(testlog PRIVATE -Wall -Wextra)
