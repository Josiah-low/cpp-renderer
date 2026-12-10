cmake_minimum_required(VERSION 3.21)
project(renderer CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(renderer src/main.cpp)
target_compile_options(renderer PRIVATE -Wall -Wextra -Wpedantic)