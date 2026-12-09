# for comparison - wrapper for comformal-similarity-map
add_executable(CSM_bin CSM.cpp)
target_include_directories(CSM_bin PRIVATE util)
target_link_libraries(CSM_bin PUBLIC igl::core)
target_compile_options(CSM_bin PRIVATE
  -Wall -Wpedantic -Wextra -Werror
)