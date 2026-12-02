cmake_minimum_required(VERSION 3.20)

project(Translation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(Translation translation.cpp)

target_link_libraries(Translation PRIVATE
    glfw
    glad::glad
    OpenGL::GL
)
