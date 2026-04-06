cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 收集源文件
file(GLOB SRC_FILES "${CMAKE_SOURCE_DIR}/src/*.cpp")

# 创建可执行文件
add_executable(SnakeGame ${SRC_FILES})

# Windows下链接必要的库
if(WIN32)
    target_link_libraries(SnakeGame)
endif()