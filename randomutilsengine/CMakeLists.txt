# No lie. This is a slightly modified preset off of stack overflow because I am too lazy to make my own CMakeList.

cmake_minimum_required(VERSION 3.20)
project(MyCrossPlatformApp LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(randomutils SHARED
    src/Program.cpp 
    src/TickTackToe.cpp
)

target_include_directories(randomutils PRIVATE include)

if(WIN32 AND MINGW)
    target_link_options(randomutils PRIVATE -static -static-libgcc -static-libstdc++)
endif()