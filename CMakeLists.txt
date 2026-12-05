cmake_minimum_required(VERSION 3.20)
project(board_game_engine)

set(CMAKE_CXX_STANDARD 17)

include_directories(Files)

add_executable(
        Files/Numerical_Board.cpp
        Files/Numerical_Board.h


)

add_executable(XO_Windows_App
        Files/XO-Windows.cpp
)