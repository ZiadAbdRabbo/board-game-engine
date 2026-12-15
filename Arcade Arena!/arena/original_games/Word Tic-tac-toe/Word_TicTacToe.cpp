#include "Word_TicTacToe.h"

int main() {
    auto dict = load_dictionary("dic.txt");
    if (!dict || dict->empty()) {
        std::cout << "Could not load dic.txt - put it next to the program (working directory).\n";
        return 1;
    }
    auto board = std::make_shared<WordBoard>(dict);
    auto ui = std::make_shared<WordUI>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
    return 0;
}
