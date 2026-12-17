# io CMake

add_library(io_lib STATIC)

# define source files

target_sources(io_lib
    PRIVATE
        OutputFields.cpp
    PUBLIC
        OutputFields.hpp
)


target_include_directories(io_lib PUBLIC "../core/")
target_include_directories(io_lib PUBLIC "../utils/")
target_include_directories(io_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
