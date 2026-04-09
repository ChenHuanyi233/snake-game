cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

file(GLOB SRC_FILES "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(SnakeGame ${SRC_FILES})

if(WIN32)
    target_compile_definitions(SnakeGame PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()