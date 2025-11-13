#pragma once
#include <iostream>

inline void tapi_terminate() {
    std::cerr << "[FATAL] Unhandled exception, program quit unexpectedly.\n[FATAL] Package state may be corrupted!";
    std::abort();
}
