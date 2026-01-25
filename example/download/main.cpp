#include <curl/curl.h>
#include <fstream>
#include <string>
#include <tapi/download.hpp>

int main() {
    std::string url;
    std::cout << "Enter URL: ";
    std::getline(std::cin, url);
    curl_global_init(CURL_GLOBAL_DEFAULT);
    std::ofstream file("downloaded", std::ios::binary | std::ios::out);
    CURL* handle = net::prep_handle(url, &file);
    curl_easy_setopt(handle, CURLOPT_FOLLOWLOCATION, 1);
    CURLcode result = curl_easy_perform(handle);
    std::clog << "Curl code: " << curl_easy_strerror(result) << std::endl;
    long code;
    if (result == CURLE_OK) {
        curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &code);
        std::clog << "HTTP code: " << code << std::endl;
    }
    file.close();
    curl_global_cleanup();
}
