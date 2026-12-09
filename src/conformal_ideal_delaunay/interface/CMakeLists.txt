# Setup for scripts utilizing interface

add_library(ConformalInterfaceLib
    INTERFACE
)

target_include_directories(ConformalInterfaceLib 
    INTERFACE 
       ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ConformalInterfaceLib 
    INTERFACE
        ConformalCoreCppLib
)

