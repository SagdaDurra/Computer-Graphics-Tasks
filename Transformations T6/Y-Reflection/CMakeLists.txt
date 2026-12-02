cmake_minimum_required(VERSION 3.20)

project(YReflection LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(YReflection y_reflection.cpp)

target_link_libraries(YReflection PRIVATE
    glfw
    glad::glad
    OpenGL::GL
)
