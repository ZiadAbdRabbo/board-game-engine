cmake_minimum_required(VERSION 3.26)
project(board_game_engine)

set(CMAKE_CXX_STANDARD 17)

include_directories(Files)
add_executable(board_game_engine
        Menu.cpp
        Menu.h
        Numerical_Tic-Tac_Toe/Numerical_Board.cpp
        Numerical_Tic-Tac_Toe/Numerical.Board.h
        Numerical_Tic-Tac_Toe/Numerical_UI.cpp
        Numerical_Tic-Tac_Toe/Numerical_UI.h
        Numerical_Tic-Tac_Toe/XO_Game.cpp
        Numerical_Tic-Tac_Toe/XO_Game.h
        MemoryBoard/MemoryBoard.cpp
        MemoryBoard/MemoryBoard.h
        MemoryBoard/MemoryUI.cpp
        MemoryBoard/MemoryUI.h
        SUSBoard/BoardGame_Framework.h
        SUSBoard/SUS_Board.h
        SUSBoard/SUS_Board.cpp
        SUSBoard/SUS_UI.h
        SUSBoard/SUS_UI.cpp
        Game7/Tic_Tac_Toe_4x4.cpp
        Game7/Tic_Tac_Toe_4X4.h
        FourInARow_Board/FourInRow_Board.h
        FourInARow_Board/FourInARow_Board.cpp
        FourInARow_Board/FourInARow_UI.h
        FourInARow_Board/FourInRow_UI.cpp
        Game8/PyramidBoard.cpp
        Game8/PyramidBoard.h
        Game11/InfinityXO.cpp
        Game11/InfinityXO.h

)
target_include_directories(board_game_engine PRIVATE
        MemoryBoard
        Numerical_Tic-Tac_Toe
        SUSBoard
        FourInARow_Board
        Game7
        Game8
        Game11
   
)

