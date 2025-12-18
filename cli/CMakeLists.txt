cmake_minimum_required(VERSION 3.10...4.1.2)

project(SudokuCpp
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sudoku
    src/main.cpp
)

# ★ MSVC のときはソースを UTF-8 として扱う
if (MSVC)
    target_compile_options(sudoku PRIVATE /utf-8)
endif()
