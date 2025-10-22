cmake_minimum_required(VERSION 4.0)

project(tapi LANGUAGES C CXX)
set(TAPI_SRC
    src/main.cpp
    src/download.cpp
    src/curl_callbacks.cpp
    src/paths.cpp
    src/repos.cpp
)
set(TAPI_HEADERS
    include/tapi/getenv.hpp
    include/tapi/curl_callbacks.hpp
    include/tapi/download.hpp
    include/tapi/paths.hpp
    include/tapi/crash_handler.hpp

)
include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)
find_package(CURL REQUIRED)
FetchContent_MakeAvailable(nlohmann_json)

add_executable(tapi
    ${TAPI_SRC}
    ${TAPI_HEADERS}
)
set_target_properties(tapi PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
)
target_include_directories(tapi PUBLIC include)
target_link_libraries(tapi PUBLIC
    nlohmann_json::nlohmann_json
    CURL::libcurl
)
