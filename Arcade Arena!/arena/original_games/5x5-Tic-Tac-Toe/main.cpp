#include "FiveByFive_TicTacToe.h"

int main() {
    auto board = std::make_shared<FiveBoard>();
    auto ui = std::make_shared<FiveUI>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
    return 0;
}
