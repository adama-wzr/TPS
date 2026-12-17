# solvers CMake

add_library(solvers_lib STATIC)

# define source files

target_sources(solvers_lib
    PRIVATE
        CPU_Solvers.cpp
    PUBLIC
        Include_Solvers.hpp
        CPU_Solvers.hpp
)

find_package(OpenMP REQUIRED)

target_link_libraries(solvers_lib PRIVATE OpenMP::OpenMP_CXX)

target_include_directories(solvers_lib PUBLIC "../core/")
target_include_directories(solvers_lib PUBLIC "../utils/")
target_include_directories(solvers_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
