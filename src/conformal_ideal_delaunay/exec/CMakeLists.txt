# Setup for C++ scripts
add_executable(script_conformal script_conformal.cpp)

# Boost required for Pickle-like (C++ object serializing to file) 
# functionality inside script_conformal
find_package(Boost REQUIRED) 

target_link_libraries(script_conformal
    PRIVATE
        ConformalInterfaceLib 
        CLI11::CLI11
)

# Retrieve MPFR and GMP .dll from Conda environment to include with 
# script_conformal.exe on Windows
if (MSVC)
    if(NOT CONDA_ENV_DIR)
        # Converts native path into CMake-style path
        file(TO_CMAKE_PATH "$ENV{CONDA_PREFIX}" CONDA_ENV_DIR)
    endif()

    # Searching only Library/bin folder
    file(GLOB dlls
            # TODO: might be better to have a more flexible way to retrieve these .dll 
            "${CONDA_ENV_DIR}/Library/bin/libgmp-10.dll"
            "${CONDA_ENV_DIR}/Library/bin/libmpfr-6.dll")

    # Copy over found DLLs alongside script_conformal.exe
    foreach(dll_filedir IN LISTS dlls)
        add_custom_command(TARGET script_conformal POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${dll_filedir}" $<TARGET_FILE_DIR:script_conformal>
            VERBATIM)
    endforeach()

    # Printing DLLs found (or not)
    if(NOT dlls)
        message(WARNING "No GMP/MPFR DLLs in ${CONDA_ENV_DIR}/Library/bin")
    endif()
    message(STATUS "Copying DLLs: ${dlls}")

endif()