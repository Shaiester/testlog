#pragma once

#include <string>
#include <vector>

namespace testlog {

int cmd_init(const std::string& db_path, const std::vector<std::string>& args);

}  // namespace testlog
