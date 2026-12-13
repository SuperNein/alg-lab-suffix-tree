cmake_minimum_required(VERSION 3.20)
project(longest_common_substring LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# default: Release
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_library(compiler_warnings INTERFACE)
target_compile_options(compiler_warnings INTERFACE -Wall -Wextra -Wpedantic -Werror)

add_library(suffix_tree STATIC
    src/suffix_tree.cpp
    src/lcs.cpp
)
target_include_directories(suffix_tree PUBLIC include)
target_link_libraries(suffix_tree PRIVATE compiler_warnings)

add_executable(lcs src/main.cpp)
target_link_libraries(lcs PRIVATE suffix_tree compiler_warnings)

add_executable(lcs_benchmark EXCLUDE_FROM_ALL benchmarks/construction.cpp)
target_link_libraries(lcs_benchmark PRIVATE suffix_tree compiler_warnings)
