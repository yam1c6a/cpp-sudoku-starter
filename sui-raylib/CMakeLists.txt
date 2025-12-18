cmake_minimum_required(VERSION 3.16...4.1.2)

project(SudokuRaylib
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# raylib を取得
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.0
)
FetchContent_MakeAvailable(raylib)

add_executable(sudoku
    src/main.cpp
)

target_link_libraries(sudoku PRIVATE raylib)

if (MSVC)
    target_compile_options(sudoku PRIVATE /utf-8)
endif()
