cmake_minimum_required(VERSION 3.21)
project(ArcadeHubQt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets Multimedia)

configure_file(dic.txt dic.txt COPYONLY)

qt_add_executable(ArcadeHubQt
    main.cpp
    MainWindow.h
    MainWindow.cpp
    GameCatalog.h
    GameCatalog.cpp
    NeonCard.h
    NeonCard.cpp
    BoardWidget.h
    BoardWidget.cpp
    arcade_sounds.qrc
)

target_link_libraries(ArcadeHubQt PRIVATE Qt6::Widgets Qt6::Multimedia)
