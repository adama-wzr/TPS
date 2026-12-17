# models CMake

add_library(models_lib STATIC)

# define source files

target_sources(models_lib
    PRIVATE
        LidDriven.cpp
    PUBLIC
        ImportAll_models.h
        LidDriven.hpp
)

find_package(OpenMP REQUIRED)

target_link_libraries(models_lib
    PRIVATE
        OpenMP::OpenMP_CXX
        solvers_lib
        io_lib
        utils_lib
        core_lib
)

target_include_directories(models_lib PUBLIC "../core/")
target_include_directories(models_lib PUBLIC "../utils/")
target_include_directories(models_lib PUBLIC "../solvers/")
target_include_directories(models_lib PUBLIC "../io/")
target_include_directories(models_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
