#include "tapi/getenv.hpp"
#include <optional>
#include <filesystem>
namespace paths {
    const std::optional<std::filesystem::path> tapi_home = getenv_s("TAPI_HOME");
    const std::optional<std::filesystem::path> tapi_config_home = getenv_s("TAPI_CONFIG_HOME");
    const std::optional<std::filesystem::path> tapi_state_home = getenv_s("TAPI_STATE_HOME");
    const std::optional<std::filesystem::path> config_home = getenv_s("XDG_CONFIG_HOME");
    const std::optional<std::filesystem::path> state_home = getenv_s("XDG_STATE_HOME");
    const std::optional<std::filesystem::path> user_home = getenv_s("HOME");
    bool bad_config_paths = false;
    const std::filesystem::path package_lists = []() -> std::filesystem::path {
        if (tapi_state_home)
            return *tapi_state_home / "lists";
        else if (tapi_home)
            return *tapi_home / "state/lists";
        else if (state_home)
            return *state_home / "tapi/lists";
        else if (user_home)
            return *user_home / ".local/state/tapi/lists";
        else
            bad_config_paths = true;
        return "/tmp/tapi_bad_path/";
    }();
    const std::filesystem::path repo_configs = []() -> std::filesystem::path {
        if (tapi_config_home)
            return *tapi_config_home / "repos.d";
        else if (tapi_home)
            return *tapi_home / "config/repos.d";
        else if (config_home)
            return *config_home / "tapi/repos.d";
        else if (user_home)
            return *user_home / ".config/tapi/repos.d";
        else
            bad_config_paths = true;
        return "/tmp/tapi_bad_path/";
    }();
}
