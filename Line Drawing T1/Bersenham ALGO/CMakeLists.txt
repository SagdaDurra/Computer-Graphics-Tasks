
cmake_minimum_required(VERSION 3.20)

project(BresenhamLineDrawing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)


add_executable(bresenham Bersenahm-Algo.cpp)

target_link_libraries(bresenham PRIVATE glfw glad::glad)
