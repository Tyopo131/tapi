#include <iostream>
#include <tapi/paths.hpp>
#include <tapi/crash_handler.hpp>
/*
int main(int argc, char* argv[]) {
    std::set_terminate(tapi_terminate);
    if (paths::bad_config_paths) {
        std::cerr << R"qq_&&(
[FATAL] No viable config paths!
    Tried '$TAPI_---_HOME' but it isn't set!
    Tried '$XDG_---_HOME' but it isn't set!
    Tried '$HOME/---' but $HOME not set!
)qq_&&";
        return -5;
    }
}
*/
