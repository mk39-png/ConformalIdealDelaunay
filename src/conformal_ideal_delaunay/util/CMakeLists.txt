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

# Puts current directory to target's header search path
target_include_directories(ConformalUtilLib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Links to main library in project root folder
target_link_libraries(ConformalUtilLib
    PUBLIC
        igl::core
        igl::glfw
)


