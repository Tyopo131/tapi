#include <expected>
#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>
#include <vector>

namespace repos {
    std::expected<std::vector<nlohmann::json>, std::error_code> get_repos(
        std::filesystem::path path) {
        namespace fs = std::filesystem;
        std::error_code err;
        const bool is_directory = fs::is_directory(path, err);
        if (err) {
            return std::unexpected(err);
        }
        if (!is_directory) {
            return std::unexpected(std::make_error_code(std::errc::not_a_directory));
        }
        std::vector<nlohmann::json> repo_list;
        for (fs::recursive_directory_iterator it(path); it != fs::recursive_directory_iterator();
             it.increment(err)) {
            if (err)
                return std::unexpected(err);
            if (it->path().filename().native().starts_with(static_cast<fs::path::value_type>('.'))) {
                if (fs::is_directory(it->path()))
                    it.disable_recursion_pending();
                continue;
            }
            if (fs::is_directory(it->path()))
                continue;
            std::ifstream file(it->path());
            if (!file)
                continue;
            nlohmann::json current_repo;
            bool skip_flag = false;
            try {
                file >> current_repo;
            } catch (const nlohmann::json::parse_error &) {
                skip_flag = true;
            } catch (...) {
                throw;
            }
            if (skip_flag)
                continue;
            if (!(current_repo.contains("url") && current_repo.contains("name")))
                continue;
            repo_list.push_back(std::move(current_repo));
        }
        return repo_list;
    }
}
