#include <cstddef>
#include <curl/curl.h>
#include <iostream>
#include <memory>
#include <tapi/curl_callbacks.hpp>
#include <tapi/errors.hpp>
#include <tapi/getenv.hpp>
#include <vector>

namespace net {
    CURL* prep_handle(std::string url, std::ostream* stream) {
        CURL* curl = curl_easy_init();
        // Grab the file
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &stream);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_to_stream);
        return curl;
    }
    CURLcode download(std::string url, std::ostream* stream) {
        CURL* curl = prep_handle(url, stream);
        // Grab the file and return the result
        return curl_easy_perform(curl);
    }
    std::vector<CURLcode> download_multi(std::vector<std::unique_ptr<CURL>> downloads,
                                         std::size_t max_connections) {
        CURLM* handle = curl_multi_init();
        for (auto& download : downloads) {
            curl_multi_add_handle(handle, std::move(download.get()));
        }
        curl_multi_setopt(handle, CURLMOPT_MAX_TOTAL_CONNECTIONS, max_connections);
        int running;
        curl_multi_perform(handle, &running);
    }
}
