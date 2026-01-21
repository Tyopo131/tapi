#include <cstddef>
#include <curl/curl.h>
#include <iostream>
#include <tapi/download.hpp>
#include <tapi/errors.hpp>
#include <tapi/getenv.hpp>
std::size_t net::callbacks::write_to_stream(const char* ptr,
                                            std::size_t size,
                                            std::size_t nmemb,
                                            void* userdata) {
    std::ostream* stream = static_cast<std::ostream*>(userdata);
    size_t total = size * nmemb;
    stream->write(ptr, total);
    return total;
}
net::MultiDownload::MultiDownload() {
    share = curl_share_init();
    curl = curl_multi_init();
    _running = 0;
}
net::MultiDownload::~MultiDownload() {
    curl_share_cleanup(share);
    curl_multi_cleanup(curl);
}
void net::MultiDownload::update() {
    curl_multi_perform(curl, &_running);
}
int net::MultiDownload::running() {
    return _running;
}
CURLcode net::download(std::string url, std::ostream* stream) {
    CURL* curl = prep_handle(url, stream);
    // Grab the file
    CURLcode code = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    // Return the result
    return code;
}
[[nodiscard]] CURL* net::prep_handle(std::string url, std::ostream* stream) {
    CURL* curl = curl_easy_init();
    // Grab the file
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, stream);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, callbacks::write_to_stream);
    return curl;
}
