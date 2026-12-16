cmake_minimum_required(VERSION 3.26)
project(board_game_engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)
set(GAME_SOURCES
        Numerical_Tic-Tac_Toe/Numerical_Board.cpp
        Numerical_Tic-Tac_Toe/Numerical_UI.cpp
        Numerical_Tic-Tac_Toe/Numerical.Board.h
        Numerical_Tic-Tac_Toe/Numerical_UI.h


        MemoryBoard/MemoryBoard.cpp
        MemoryBoard/MemoryUI.cpp
        MemoryBoard/MemoryUI.h
        MemoryBoard/MemoryBoard.h



        SUSBoard/SUS_Board.cpp
        SUSBoard/SUS_UI.cpp
        SUSBoard/SUS_UI.h
        SUSBoard/SUS_Board.h
        SUSBoard/BoardGame_Framework.h


        Game7/Tic_Tac_Toe_4x4.cpp

        FourInARow_Board/FourInARow_Board.cpp
        FourInARow_Board/FourInRow_UI.cpp

        Game8/PyramidBoard.cpp

        Game11/InfinityXO.cpp

        Misère_Tic-Tac-Toe/Misère_Tic-Tac-Toe.cpp
        Misère_Tic-Tac-Toe/XO_Game.cpp
        Misère_Tic-Tac-Toe/Misère_Tic-Tac-Toe.h
Misère_Tic-Tac-Toe/XO_Game.h

        Diamond_Tic-Tac-Toe/Diamond_Tic-Tac-Toe.cpp
)

set(GAME_INCLUDES
        .
        Files
        MemoryBoard
        Numerical_Tic-Tac_Toe
        SUSBoard
        FourInARow_Board
        Game7
        Game8
        Game11
        Misère_Tic-Tac-Toe
        5x5-Tic-Tac-Toe
        Word Tic-tac-toe
        Diamond_Tic-Tac-Toe
)

add_executable(board_game_engine
        Main.cpp
        ${GAME_SOURCES}
)

add_executable(arcade_gui
        "Arcade Arena!/arena/main.cpp"
        "Arcade Arena!/arena/MainWindow.cpp"
        "Arcade Arena!/arena/BoardWidget.cpp"
        "Arcade Arena!/arena/BoardWidget.h"
        "Arcade Arena!/arena/GameCatalog.cpp"
        "Arcade Arena!/arena/GameCatalog.h"
        "Arcade Arena!/arena/NeonCard.cpp"
        "Arcade Arena!/arena/NeonCard.h"
        "Arcade Arena!/arena/arcade_sounds.qrc"
        ${GAME_SOURCES}
)

target_include_directories(arcade_gui PRIVATE
        ${GAME_INCLUDES}
        "Arcade Arena!/arena"
)

target_link_libraries(arcade_gui PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Multimedia
)
