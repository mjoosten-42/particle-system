cmake_minimum_required(VERSION 3.10)

project(particle-system LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

set(SOURCES lib/glad/src/glad.c src/main.cpp src/shaders.cpp)

add_executable(particle-system ${SOURCES})

target_include_directories(particle-system PRIVATE include)
target_include_directories(particle-system PRIVATE lib/glad/include)

find_package(glfw3 REQUIRED)

target_link_libraries(particle-system glfw)
