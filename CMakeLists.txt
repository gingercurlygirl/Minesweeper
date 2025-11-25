cmake_minimum_required(VERSION 4.0)
project(Minesweeper)

set(CMAKE_CXX_STANDARD 20)

add_executable(Minesweeper
        Game.cpp
        Game.h)

target_sources(Minesweeper
        PRIVATE
        main.cpp
        Field.cpp
        Field.h
)
