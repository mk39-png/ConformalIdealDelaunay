# 
# Build C++ core library
# 

# only wrap cpp impl - could be used directly w/o pybind
# bundles library with the application.
# which includes the Pybind library and C++ scripts
add_library(ConformalCoreCppLib
    STATIC
        Halfedge.cc
        OverlayMesh.cc
        BarycenterMapping.cc
)

# memory-independent code with relative addressing
set_target_properties(ConformalCoreCppLib 
  PROPERTIES 
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(ConformalCoreCppLib 
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${MPFR_INCLUDE_DIR}
        ${GMP_INCLUDE_DIR}
)
target_link_libraries(ConformalCoreCppLib 
    PUBLIC
        igl::core 
        spdlog::spdlog
        ${MPFR_LIBRARIES} 
        ${GMP_LIBRARIES}
        ConformalUtilLib
)


# 
# Build Pybind functions
# 
add_library(ConformalCorePyLib 
    MODULE
        Halfedge.cc
        OverlayMesh.cc
        BarycenterMapping.cc
        ConformalPybind.cpp
)

target_include_directories(ConformalCorePyLib 
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${MPFR_INCLUDE_DIR}
        ${GMP_INCLUDE_DIR}
)

target_link_libraries(ConformalCorePyLib
    PRIVATE 
        igl::core 
        igl::glfw
        pybind11::module
        spdlog::spdlog 
        ${MPFR_LIBRARIES} 
        ${GMP_LIBRARIES}
        ConformalInterfaceLib
)

# Additional library linking depending on user option 
# as to not have redundant linking.
if (RENDER_TEXTURE)
    add_compile_definitions(RENDER_TEXTURE)
        if (LIBIGL_EMBREE)
            add_compile_definitions(USE_EMBREE)
            # NOTE: ConformalUtilLib includes "plot" and its associated functions
            target_link_libraries(ConformalCorePyLib 
                PRIVATE 
                igl::embree 
                ConformalUtilLib
            )
    else()
        target_link_libraries(ConformalCorePyLib 
            PRIVATE 
            ConformalUtilLib
        )
    endif()
endif()


set_target_properties(ConformalCorePyLib 
  PROPERTIES 
  LIBRARY_OUTPUT_DIRECTORY 
    ${PROJECT_SOURCE_DIR}/py
)
set_target_properties(ConformalCorePyLib 
  PROPERTIES 
  PREFIX 
    "${PYTHON_MODULE_PREFIX}"
)

if (MSVC)
  set_target_properties(ConformalCorePyLib PROPERTIES SUFFIX ".pyd")
  
  # need to copy dependent dlls to the same folder as ConformalCorePyLib
  get_target_property(other_libs ConformalCorePyLib INTERFACE_LINK_LIBRARIES)
  set(locations)
  list(APPEND locations ${main_lib} ${other_libs})
  foreach(location ${locations})
    string(REGEX MATCH "^(.*)\\.[^.]*$" dummy ${location})
    set(location "${CMAKE_MATCH_1}.dll")
    if(EXISTS "${location}" AND location MATCHES "^.*\\.dll$")
      add_custom_command(TARGET ConformalCorePyLib POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different "${location}" $<TARGET_FILE_DIR:conformal_py>)
    endif()
  endforeach()

endif()
