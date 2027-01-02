cmake_minimum_required(VERSION 3.21)
project(cpp-renderer CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(raytracer 
    src/raytracer/main.cpp 
    src/raytracer/raytracer.cpp
)
target_include_directories(raytracer PRIVATE src)
target_compile_options(raytracer PRIVATE -Wall -Wextra -Wpedantic)

add_executable(rasterizer 
    src/rasterizer/main.cpp
    src/rasterizer/rasterizer.cpp
    src/rasterizer/clipping.cpp
)
target_include_directories(rasterizer PRIVATE src)
target_compile_options(rasterizer PRIVATE -Wall -Wextra -Wpedantic)
