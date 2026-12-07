#include <iostream>
#include <limits>
#include <memory>
#include "BoardGame_Framework.h"
#include "MemoryBoard.h"
using namespace std;
using namespace bgf;

class MemoryUI : public ConsoleUI<char>
{
public:
    MemoryUI() : ConsoleUI<char>(3) {}

    array<shared_ptr<Player<char>>, 2> setup_players() override
    {
        display_message("=== Memory Tic-Tac-Toe ===");
        display_message("Marks are hidden (?) after they are placed. Remember them!\n");

        array<shared_ptr<Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };
        const string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

        for (int i = 0; i < 2; i++)
        {
            string name = prompt_player_name(labels[i]);
            PlayerType type = prompt_player_type(labels[i]);

            if (type == PlayerType::HUMAN)
                players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
            else
                players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        }
        return players;
    }

    optional<Move<char>> get_human_move(const Player<char>& player) override
    {
        cout << player.get_name() << " (" << player.get_symbol()
             << ") - enter row and column (0-2), e.g. 1 2: ";

        int r, c;
        if (!(cin >> r >> c))
        {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nullopt; 
        }
        return Move<char>(r, c, player.get_symbol());
    }
};

int main()
{
    auto ui = make_shared<MemoryUI>();
    auto board = make_shared<MemoryBoard>();

    auto players = ui->setup_players();

    GameEngine<char> engine(board, players, ui);
    engine.run();

    
    ui->display_message("The real board was:");
    ui->display_board_matrix(board->get_board_matrix());
    return 0;
}
