cmake_minimum_required(VERSION 3.15)

project(mchess C CXX)

set(CMAKE_BUILD_TYPE Build)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "src/*.cpp" "src/*.c"
)

add_executable(mchess ${SOURCES})
