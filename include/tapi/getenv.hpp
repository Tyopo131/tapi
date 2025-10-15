#pragma once
#include <cstdlib>
#include <optional>
#include <string>

inline const std::optional<std::string> getenv_s(std::string_view name) {
    const char *result = std::getenv(name.data());
    if (result)
        return result;
    else
        return {};
}
