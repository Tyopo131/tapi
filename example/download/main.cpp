#include <curl/curl.h>
#include <fstream>
#include <tapi/download.hpp>

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    std::ofstream file("downloaded", std::ios::binary | std::ios::out);
    CURL* handle = net::prep_handle("https://chatgpt.com/c/696d0093-dccc-8390-9d83-2c79dd3822d2",
                                    &file);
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
