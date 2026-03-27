cmake_minimum_required(VERSION 3.24)

project(DoodleJumpClone VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.zip
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
)

FetchContent_MakeAvailable(raylib)

add_executable(
    doodle_jump
    src/main.cpp
    src/Game.cpp
    src/entities/Player.cpp
    src/systems/WorldGenerator.cpp
)

target_include_directories(doodle_jump PRIVATE src)
target_link_libraries(doodle_jump PRIVATE raylib)

if (MSVC)
    target_compile_options(doodle_jump PRIVATE /W4 /permissive-)
else ()
    target_compile_options(doodle_jump PRIVATE -Wall -Wextra -Wpedantic)
endif ()
