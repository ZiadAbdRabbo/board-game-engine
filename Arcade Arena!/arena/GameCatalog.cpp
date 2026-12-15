
#include "GameCatalog.h"

const QVector<GameInfo>& gameCatalog()
{
    static const QVector<GameInfo> games = {
        {
            QStringLiteral("misere"),
            QStringLiteral("Misère Tic-Tac-Toe"),
            QStringLiteral("The twist: completing a line makes you lose."),
            QStringLiteral("Take turns placing X and O. Avoid completing a row, column, or diagonal. The first player to make a line loses."),
            QStringLiteral("misere"),
            true, 3, 3
        },
        {
            QStringLiteral("memory"),
            QStringLiteral("Memory Board"),
            QStringLiteral("The marks are hidden after each move. Remember their positions and make a line of three."),
            QStringLiteral("Players place X and O, but every placed mark is hidden. Remember the board and make a row, column, or diagonal of three to win."),
            QStringLiteral("memory"),
            true, 4, 4
        },
        {
            QStringLiteral("numerical"),
            QStringLiteral("Numerical Tic-Tac-Toe"),
            QStringLiteral("Use numbers to make the target sum."),
            QStringLiteral("Players place their available numbers in the grid. Try to make a winning line with the required total. This game has no Smart AI player."),
            QStringLiteral("numbers"),
            true, 3, 3
        },
        {
            QStringLiteral("sus"),
            QStringLiteral("SUS"),
            QStringLiteral("Make the word S-U-S in a line."),
            QStringLiteral("Take turns placing S or U. Score by completing S-U-S horizontally, vertically, or diagonally. The higher score wins."),
            QStringLiteral("sus"),
            true, 3, 3
        },
        {
            QStringLiteral("word"),
            QStringLiteral("Word Tic-Tac-Toe"),
            QStringLiteral("Build words on the board."),
            QStringLiteral("Place letters to complete valid words according to the game's word rules. This game uses the word list supplied with the project."),
            QStringLiteral("word"),
            true, 3, 3
        },
        {
            QStringLiteral("five"),
            QStringLiteral("5×5 Tic-Tac-Toe"),
            QStringLiteral("A bigger board. A bigger challenge."),
            QStringLiteral("Take turns placing X and O on the 5×5 grid. Complete the required line of marks before your opponent."),
            QStringLiteral("five"),
            true, 5, 5
        },
        {
            QStringLiteral("diamond"),
            QStringLiteral("Diamond Tic-Tac-Toe"),
            QStringLiteral("A board with a different shape."),
            QStringLiteral("Play on the diamond-shaped board. Place your mark in an empty cell and try to complete the game's winning line."),
            QStringLiteral("diamond"),
            true, 5, 5
        },
        {
            QStringLiteral("four"),
            QStringLiteral("Four in a Row"),
            QStringLiteral("Connect four before your opponent."),
            QStringLiteral("Drop your mark into a column. The pieces stack from the bottom. Connect four horizontally, vertically, or diagonally."),
            QStringLiteral("four"),
            true, 6, 7
        },
        {
            QStringLiteral("fourbyfour"),
            QStringLiteral("4×4 Tic-Tac-Toe"),
            QStringLiteral("Classic strategy on a larger grid."),
            QStringLiteral("Take turns placing X and O on the 4×4 board. Complete the required line to win."),
            QStringLiteral("fourbyfour"),
            true, 4, 4
        },
        {
            QStringLiteral("pyramid"),
            QStringLiteral("Pyramid Tic-Tac-Toe"),
            QStringLiteral("A pyramid-shaped board game."),
            QStringLiteral("Choose an empty position on the pyramid board and try to create the winning pattern."),
            QStringLiteral("pyramid"),
            true, 3, 5
        },
        {
            QStringLiteral("infinity"),
            QStringLiteral("Infinity XO"),
            QStringLiteral("A fresh twist on XO."),
            QStringLiteral("Play by placing X and O according to Infinity XO's board rules. This game has no Smart AI player."),
            QStringLiteral("infinity"),
            true, 3, 3
        }
    };

    return games;
}
