#pragma once
#include <expected>
#include <nlohmann/json.hpp>
#include <vector>
namespace repos {
    std::expected<std::vector<nlohmann::json>, std::error_code> get_repos(std::filesystem::path path);
}
