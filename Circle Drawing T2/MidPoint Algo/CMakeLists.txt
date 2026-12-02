cmake_minimum_required(VERSION 3.20)
project(MidPointAlgo LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
add_executable(MidPointAlgo MidPointAlgo.cpp)
target_link_libraries(MidPointAlgo PRIVATE
glfw
glad::glad
OpenGL::GL)