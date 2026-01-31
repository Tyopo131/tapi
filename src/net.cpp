#include <chrono>
#include <cstddef>
#include <curl/curl.h>
#include <iostream>
#include <span>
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
template<typename OptionType>
CURLMcode net::MultiDownload::setOpt(CURLoption option, OptionType value) {
    return curl_multi_setopt(curl, option, value);
}
CURLMcode net::MultiDownload::add_handle(Download&& handle) {
    return CURLMcode();
}
CURLMcode net::MultiDownload::wait(std::chrono::milliseconds timeout,
                                   std::span<curl_waitfd> extra_file_descriptors,
                                   int* numfds) {
    return curl_multi_poll(curl,                          // Our handle
                           extra_file_descriptors.data(), // Extra file descriptors as a C array
                           extra_file_descriptors.size(), // Provide size of C array
                           timeout.count(),               // Timeout in milliseconds
                           numfds // Number of file descriptors awake after (who even uses this?)
    );
}

CURLMcode net::MultiDownload::update() {
    return curl_multi_perform(curl, &_running);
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
net::MultiDownload::Download::Download() {}
