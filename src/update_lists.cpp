#include <filesystem>
#include <system_error>
#include <tapi/errors.hpp>
#include <tapi/paths.hpp>
#include <tapi/repos.hpp>
#include <vector>

std::vector<Error<std::error_code>> update_lists(std::filesystem::path repos = paths::repo_configs,
                                                 std::filesystem::path lists = paths::package_lists) {
    // return std::vector<std::error_code>();
}
