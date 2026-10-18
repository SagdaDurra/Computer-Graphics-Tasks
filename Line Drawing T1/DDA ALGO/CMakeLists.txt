
cmake_minimum_required(VERSION 3.20)

project(LineDrawing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glad CONFIG REQUIRED)

add_executable(dda DDA-Algo.cpp)

target_link_libraries(dda PRIVATE glfw glad::glad OpenGL::GL)
