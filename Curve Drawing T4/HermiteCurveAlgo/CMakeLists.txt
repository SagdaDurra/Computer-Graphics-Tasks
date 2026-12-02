cmake_minimum_required(VERSION 3.20)
project(HermiteCurveAlgo LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
add_executable(HermiteCurveAlgo HermiteCurve.cpp)
target_link_libraries(HermiteCurveAlgo PRIVATE
glfw
glad::glad
OpenGL::GL)