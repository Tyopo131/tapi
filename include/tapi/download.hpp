#pragma once
#include <chrono>
#include <cstddef>
#include <curl/curl.h>
#include <iostream>
#include <queue>
#include <span>
#include <tapi/errors.hpp>
#include <tapi/getenv.hpp>
#include <vector>

namespace net {
    namespace callbacks {
        std::size_t write_to_stream(const char* ptr,
                                    std::size_t size,
                                    std::size_t nmemb,
                                    void* userdata);
    }
    class MultiDownload {
    protected:
        class Download {
            CURL* handle;
            Download();
            Download(Download&& other);
            Download(const Download& other) = delete;
            Download& operator=(const Download& other) = delete;
            Download& operator=(Download&& other);
            ~Download();
        };
        CURLM* curl;
        CURLSH* share;
        int _running;
        std::queue<Download> completed;

    public:
        template<typename OptionType>
        CURLMcode setOpt(CURLoption, OptionType);
        CURLMcode update();
        void update_until_all_done();
        CURLMcode wait(std::chrono::milliseconds timeout = std::chrono::milliseconds(500),
                       std::span<curl_waitfd> extra_file_descriptors = {},
                       int* numfds = nullptr);
        CURLMcode add_handle(Download&& handle);
        /* Maybe we'll do this
        static std::expected<
            std::vector<Error<CURLcode, std::string, CURL*>>, // Expected outcome
            Error<CURLMcode>> // Unexpected outcome
        // Perform an immediate operation.
        operator()() {
        }
        */
        MultiDownload();
        ~MultiDownload();
        int running();
        MultiDownload(const MultiDownload&) = delete;
        MultiDownload& operator=(const MultiDownload&) = delete;
    };

    [[nodiscard]] CURL* prep_handle(std::string url, std::ostream* stream);
    CURLcode download(std::string url, std::ostream* stream);
}
