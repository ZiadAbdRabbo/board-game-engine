cmake_minimum_required(VERSION 3.26)
project(board_game_engine)

set(CMAKE_CXX_STANDARD 17)

include_directories(Files)

add_executable(board_game_engine
        Menu.cpp
        Numerical_Tic-Tac_Toe/Numerical_Board.cpp
        Numerical_Tic-Tac_Toe/Numerical.Board.h
        Numerical_Tic-Tac_Toe/Numerical_UI.cpp
        Numerical_Tic-Tac_Toe/Numerical_UI.h
        Numerical_Tic-Tac_Toe/XO_Game.cpp
        Numerical_Tic-Tac_Toe/XO_Game.h
        Numerical_Tic-Tac_Toe/BoardGame_Framework.h
        MemoryBoard/BoardGame_Framework.h
        MemoryBoard/MemoryBoard.cpp
        MemoryBoard/MemoryBoard.h
        MemoryBoard/MemoryUI.cpp
        MemoryBoard/MemoryUI.h
)
target_include_directories(board_game_engine PRIVATE
        Files
        MemoryBoard
        Numerical_Tic-Tac_Toe
)


