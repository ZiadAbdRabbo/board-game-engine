cmake_minimum_required(VERSION 3.26)
project(board_game_engine)

set(CMAKE_CXX_STANDARD 17)

include_directories(Files)

add_executable(board_game_engine
    Files/main.cpp
    Files/Numerical_Board.cpp
    Files/Numerical.Board.h
    Files/Numerical_UI.cpp
    Files/Numerical_UI.h
    Files/XO-Windows.cpp
    Files/XO_Game.cpp
    Files/XO_Game.h
    Files/BoardGame_Framework.h
)