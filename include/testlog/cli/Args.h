#pragma once

#include <string>
#include <vector>
#include <optional>

namespace testlog {

// Look up "--flag" in args and return the value that follows it.
// Returns nullopt if the flag isn't present.
std::optional<std::string> get_flag(
    const std::vector<std::string>& args,
    const std::string& flag);

}  // namespace testlog
