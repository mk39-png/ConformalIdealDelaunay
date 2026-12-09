# Setup for C++ scripts

add_executable(script_conformal script_conformal.cpp)
target_link_libraries(script_conformal
    PRIVATE
        ConformalInterfaceLib 
        CLI11:CLI11
)
target_compile_options(generate_algebraic_contours
    PRIVATE
        -Wall
        -Wpedantic
        -Wextra
        -Werror    
)