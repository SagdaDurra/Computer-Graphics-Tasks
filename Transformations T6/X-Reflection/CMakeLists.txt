cmake_minimum_required(VERSION 3.20)

project(XReflection LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(XReflection x_reflection.cpp)

target_link_libraries(XReflection PRIVATE
    glfw
    glad::glad
    OpenGL::GL
)
