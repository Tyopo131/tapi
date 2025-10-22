#pragma once
#include <tapi/getenv.hpp>
#include <optional>
#include <string>

namespace paths {
    extern const std::optional<std::string> xdg_config_home;
    extern const std::optional<std::string> user_home;
    extern bool bad_config_paths;
    extern const std::string repo_configs;
}
