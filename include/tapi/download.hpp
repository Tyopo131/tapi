#include "tapi/errors.hpp"
#include <curl/curl.h>
#include <iostream>
#include <shared_mutex>
#include <string>
#include <utility>
#include <vector>

namespace net {
    typedef CURL* Operation;
    class MultiOperation {
    public:
        std::vector<std::pair<CURLcode, std::string_view>> status_list;
        std::vector<Operation> operations;
        // Will add member functions once I know what in the world i'm doing
    private:
        mutable std::shared_mutex mutex;
    };

    CURL* prep_handle(std::string url, std::ostream* stream);
    CURLcode download(std::string url, std::ostream* stream);
}
