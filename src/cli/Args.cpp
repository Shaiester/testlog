#include "testlog/cli/Args.h"

namespace testlog {

std::optional<std::string> get_flag(
    const std::vector<std::string>& args,
    const std::string& flag)
{
    for (size_t i = 0; i + 1 < args.size(); ++i) {
        if (args[i] == flag) {
            return args[i + 1];
        }
    }
    return std::nullopt;
}

}  // namespace testlog
