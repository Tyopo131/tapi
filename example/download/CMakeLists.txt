add_executable(downloadExample main.cpp)
target_link_libraries(downloadExample PRIVATE tapi)
set_target_properties(downloadExample PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
)
