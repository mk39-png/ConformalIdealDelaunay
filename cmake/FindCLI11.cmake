message(STATUS "Fetching CLI11")

# if CLI11 already here, then no need to fetch
if(TARGET CLI11::CLI11)
    return()
endif()

# fetch from remote source
include(FetchContent)
FetchContent_Declare(
    CLI11
    SYSTEM
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.7.2
)
FetchContent_MakeAvailable(CLI11)