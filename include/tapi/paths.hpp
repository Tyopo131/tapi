#pragma once
#include <filesystem>
#include <optional>
#include <tapi/getenv.hpp>

namespace paths {
    extern const std::optional<std::filesystem::path> user_home, tapi_home, tapi_config_home,
        tapi_state_home, xdg_config_home;
    extern bool bad_config_paths;
    extern const std::filesystem::path repo_configs, package_lists;
}
