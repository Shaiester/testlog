#pragma once

#include <string>
#include <vector>

namespace testlog {

int cmd_init      (const std::string& db_path, const std::vector<std::string>& args);
int cmd_build_add (const std::string& db_path, const std::vector<std::string>& args);
int cmd_build_list(const std::string& db_path, const std::vector<std::string>& args);
int cmd_run_add   (const std::string& db_path, const std::vector<std::string>& args);
int cmd_run_list  (const std::string& db_path, const std::vector<std::string>& args);
int cmd_run_show  (const std::string& db_path, const std::vector<std::string>& args);
int cmd_result_add(const std::string& db_path, const std::vector<std::string>& args);
int cmd_stats     (const std::string& db_path, const std::vector<std::string>& args);

}  // namespace testlog
