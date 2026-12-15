#include "Diamond_Tic-Tac-Toe.h"
int main()
{
    auto board = std::make_shared<Diamond_TicTacToe>();

    auto ui = std::make_shared<Diamond_tictactoeUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();

    return 0;
}