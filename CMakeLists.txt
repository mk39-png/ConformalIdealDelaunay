cmake_minimum_required(VERSION 3.16)
project(ConformalIdealDelaunay)


# 
# Setup dependencies 
# 

# Retrieve required packages
list(PREPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

# enable if MPFR is needed (which is appears to be needed based on paper results)
option(USE_MPFR             "Use extended precision"   ON)
# texture rendering plot
option(RENDER_TEXTURE       "Render results"           ON)
# enable embree for speeding up texture rendering
option(LIBIGL_EMBREE        "Use EMBREE"               ON)

# Build texture rendering application.
if (RENDER_TEXTURE)
  option(LIBIGL_OPENGL      "Use OpenGL"               ON)
  option(LIBIGL_GLFW        "Use GLFW"                 ON)
endif() 

# TODO: convert to remote fetches
set(DIR_EXT "${CMAKE_CURRENT_SOURCE_DIR}/ext")
add_compile_definitions(PYBIND)
add_subdirectory(${DIR_EXT}/libigl)
add_subdirectory(${DIR_EXT}/pybind11)
add_subdirectory(${DIR_EXT}/spdlog)

# added for M_PI definition in libigl
add_compile_definitions(_USE_MATH_DEFINES)

# load MPFR since extended precision helps with accuracy
add_compile_definitions(WITH_MPFR)
add_compile_definitions(MPFR_USE_NO_MACRO)
find_package(MPFR REQUIRED)


# 
# Building main library
# 
add_subdirectory(src/conformal_ideal_delaunay/util)
add_subdirectory(src/conformal_ideal_delaunay/core)
add_subdirectory(src/conformal_ideal_delaunay/interface)

# 
# Building scripts relying on base library
# 
option(BUILD_EXECUTABLES  "Build executable C++-based scripts"  ON)
if (BUILD_EXECUTABLES)
  find_package(CLI11 REQUIRED)
  add_subdirectory(src/conformal_ideal_delaunay/exec)
endif()