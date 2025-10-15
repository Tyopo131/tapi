#include <cstddef>
#include <istream>

std::size_t write_to_stream(char* ptr, std::size_t size, std::size_t nmemb, void* userdata) {
    std::ostream *stream = static_cast<std::ostream*>(userdata);
    size_t total = size * nmemb;
    stream->write(ptr, total);
    return total;
}
