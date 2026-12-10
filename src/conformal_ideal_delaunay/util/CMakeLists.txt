# 
# Build plot utility
# 

# Builds utilities
add_library(ConformalUtilLib
    STATIC 
        plot.cpp
)

# ON alongside STATIC-declared libraries
set_target_properties(ConformalUtilLib 
    PROPERTIES 
        POSITION_INDEPENDENT_CODE ON
)


message(STATUS "MPFR_INCLUDE_DIR = '${MPFR_INCLUDE_DIR}'")
message(STATUS "GMP_INCLUDE_DIR  = '${GMP_INCLUDE_DIR}'")
if ("${MPFR_INCLUDE_DIR}" STREQUAL "")
    message(FATAL_ERROR "MPFR ${MPFR_INCLUDE_DIR} not found!")
endif()

# Puts current directory to target's header search path
target_include_directories(ConformalUtilLib
    PUBLIC
        ${MPFR_INCLUDE_DIR}
        ${GMP_INCLUDE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Links to main library in project root folder
target_link_libraries(ConformalUtilLib
    PUBLIC
        igl::core
        igl::glfw
        ${MPFR_LIBRARIES} 
        ${GMP_LIBRARIES}
)


