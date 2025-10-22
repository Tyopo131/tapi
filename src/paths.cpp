#include "tapi/getenv.hpp"
#include <optional>
#include <string>
#include <filesystem>
namespace paths {
    const std::optional<std::filesystem::path> config_home = getenv_s("XDG_CONFIG_HOME");
    const std::optional<std::filesystem::path> state_home = getenv_s("XDG_STATE_HOME");
    const std::optional<std::filesystem::path> user_home = getenv_s("HOME");
    bool bad_config_paths = false;
    const std::filesystem::path repo_configs = []() -> std::string {
        if (config_home) return *config_home / "tapi/repos.d";
        else if (user_home) return *user_home / ".config/tapi/repos.d";
        else bad_config_paths = true;
        return "";
    }();
}
