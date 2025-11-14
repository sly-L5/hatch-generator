cmake_minimum_required(VERSION 3.12)
project(hatch_generator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hatch_generator main.cpp)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(hatch_generator PRIVATE -Wall -Wextra -O2)
endif()