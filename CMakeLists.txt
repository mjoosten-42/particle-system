cmake_minimum_required(VERSION 3.10)

project(particle-system LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

set(SOURCES
	src/main.cpp
	src/shaders.cpp
	src/Window.cpp
	src/Shader.cpp
	src/Camera.cpp
	src/Character.cpp
	src/TextRenderer.cpp
)

add_executable(particle-system ${SOURCES})

target_include_directories(particle-system PRIVATE include)

# GLFW
find_package(glfw3 REQUIRED)
target_link_libraries(particle-system glfw)

# Glad
target_sources(particle-system PRIVATE lib/glad/src/glad.c)
target_include_directories(particle-system PRIVATE lib/glad/include)

# GLM
list(APPEND CMAKE_PREFIX_PATH "lib/glm/build/glm")
find_library(GLM glm)
target_link_libraries(particle-system ${GLM})
target_include_directories(particle-system PRIVATE lib/glm)

# Freetype
find_library(FREETYPE freetype)
target_link_libraries(particle-system ${FREETYPE})
target_include_directories(particle-system PRIVATE lib/freetype/include)
