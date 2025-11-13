#pragma once
#include <optional>
#include <string>

template<typename ErrCodeTp, typename MessageTp = std::string, typename Operation = void>
struct Error {
    ErrCodeTp error;
    std::optional<MessageTp> message;
    Operation op;
};
template<typename ErrCodeTp, typename MessageTp>
struct Error<ErrCodeTp, MessageTp, void> {
    ErrCodeTp error;
    std::optional<MessageTp> message;
};
