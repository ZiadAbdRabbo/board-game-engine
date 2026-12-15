#include "BoardGame_Framework.h"
#include "MemoryBoard.h"
#include <iostream>
#include "Game11/InfinityXO.h"
#include "Numerical.Board.h"
#include "Numerical_UI.h"
#include "MemoryUI.h"
#include "SUS_Board.h"
#include "SUS_UI.h"
#include "Game7/Tic_Tac_Toe_4X4.h"
#include "FourInRow_Board.h"
#include "FourInARow_UI.h"
#include "Game8/PyramidBoard.h"


using namespace std;
void play_numerical() {
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<Numerical_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_Memory(){
    auto ui = make_shared<MemoryUI>();
    auto board = make_shared<MemoryBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();


    ui->display_message("The real board was:");
    ui->display_board_matrix(board->get_board_matrix());
}
void play_sus() {
    auto ui = make_shared<SUSConsoleUI>();
    auto board = make_shared<SUS_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_tic_tac_toe_4x4() {
    auto board = std::make_shared<TicTacToe_4x4>();
    auto ui = std::make_shared<TicTacToe_4x4_UI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_four_in_a_row() {
    auto ui = make_shared<FourInARowConsoleUI>();
    auto board = make_shared<FourInARow_Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void Play_PyramidGame() {
    auto ui = make_shared<InfinityUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_infinity() {
    auto ui = make_shared<PyramidUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "  3. SUS \n"
        << "  4. Four in a Row\n"

        <<"7. Tic_Tac_Toe_4X4 \n"
        "8. PyramidBoard \n"
        << "  9. Numerical Tic-Tac-Toe \n"
        <<"11 .Infinity Tic-Tac-Toe  \n"
        << "  13. Memory Tic-Tac-Toe \n"

            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_numerical();
                break;
            case 2:
                play_Memory();
                break;
            case 3:
                play_sus();
                break;
            case 4:
                play_four_in_a_row();
                break;

            case 7:
                play_tic_tac_toe_4x4();
            case 8:
                Play_PyramidGame();
                break;
            case 11:
                play_infinity();
                default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}