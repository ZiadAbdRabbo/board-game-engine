#include "Word Tic-tac-toe/Word_Tic_Tac_Toe.h"
#include "SUSBoard/BoardGame_Framework.h"

#include "MemoryBoard/MemoryBoard.h"
#include <iostream>
#include "Game11/InfinityXO.h"
#include "Numerical_Tic-Tac_Toe/Numerical.Board.h"
#include "Numerical_Tic-Tac_Toe/Numerical_UI.h"
#include "MemoryBoard/MemoryUI.h"
#include "SUSBoard/SUS_Board.h"
#include "SUSBoard/SUS_UI.h"
#include "Game7/Tic_Tac_Toe_4X4.h"
#include "FourInARow_Board/FourInRow_Board.h"
#include "FourInARow_Board/FourInARow_UI.h"
#include "Game8/PyramidBoard.h"
#include "Misère_Tic-Tac-Toe/Misère_Tic-Tac-Toe.h"
#include "Diamond_Tic-Tac-Toe/Diamond_Tic-Tac-Toe.h"
#include "5x5-Tic-Tac-Toe/FivebyFive_Tic_Tac_Toe.h"
#include "5x5-Tic-Tac-Toe/FivebyFive_Tic_Tac_Toe.h"
#include "Word Tic-tac-toe/Word_Tic_Tac_Toe.h"

using namespace std;
void play_numerical() {
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<Numerical_Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();}
void play_Memory(){
    auto ui = make_shared<MemoryUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    ui->display_message("The real board was:");
    ui->display_board_matrix(board->get_board_matrix());}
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
void play_PyramidGame() {
    auto ui = make_shared<PyramidUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_infinity() {
    auto ui = make_shared<InfinityUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Word_Tic_Tac_Toe() {
    auto dict = load_dictionary("dic.txt");
    if (!dict || dict->empty()) {
        std::cout << "Could not load dic.txt - put it next to the program (working directory).\n";
    }
    auto board = std::make_shared<WordBoard>(dict);
    auto ui = std::make_shared<WordUI>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Play_Misere_Tic_Tac_Toe()
{
    auto board = std::make_shared<Misère_TicTacToe>();
    auto ui = std::make_shared<Misère_TicTacToeUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();}
void play_Diamond_Tic_Tac_Toe(){
    auto board = std::make_shared<Diamond_TicTacToe>();
    auto ui = std::make_shared<Diamond_tictactoeUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FiveByFive_Tic_Tac_Toe() {
    auto board = std::make_shared<FivebyFive_Tic_Tac_Toe>();
    auto ui = std::make_shared<FiveUI>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
}
int main() {
    while (true) {
        cout << "\n==============================\n"
             << " FCAI Board Games Menu\n"
             << "1.SUS\n"
             << "2.Four in a Row\n"
             << "3.5x5 Tic-Tac-Toe\n"
             << "4.Word Tic-Tac-Toe\n"
             << "5.Misere Tic-Tac-Toe\n"
             << "6.Diamond Tic-Tac-Toe\n"
             << "7.Tic-Tac-Toe 4x4\n"
             << "8.Pyramid Tic-Tac-Toe\n"
             << "9.Numerical Tic-Tac-Toe\n"
             << "11.Infinity Tic-Tac-Toe\n"
             << "13.Memory Tic-Tac-Toe\n"
             << "0.Exit\n"
             << "Choose a game: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice) {

            case 1:
                play_sus();
                break;

            case 2:
                play_four_in_a_row();
                break;

            case 3:
                play_FiveByFive_Tic_Tac_Toe();
                break;

            case 4:
                play_Word_Tic_Tac_Toe();
                break;

            case 5:
                Play_Misere_Tic_Tac_Toe();
                break;

            case 6:
                play_Diamond_Tic_Tac_Toe();
                break;

            case 7:
                play_tic_tac_toe_4x4();
                break;

            case 8:
                play_PyramidGame();
                break;

            case 9:
                play_numerical();
                break;

            case 11:
                play_infinity();
                break;

            case 13:
                play_Memory();
                break;

            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }

    return 0;
}