#include <curl/curl.h>
#include <tapi/getenv.hpp>
#include <tapi/curl_callbacks.hpp>
#include <iostream>

CURLcode download(std::string url, std::ostream* stream) {
    CURL* curl = curl_easy_init();
    // Grab the file
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &stream);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_to_stream);
    CURLcode result = curl_easy_perform(curl);
    return result;
}
