#include <iostream>
#include <limits>
#include <memory>
#include "../SUSBoard/BoardGame_Framework.h"
#include "MemoryBoard.h"
#include "MemoryUI.h"
using namespace std;
using namespace bgf;

    MemoryUI::MemoryUI() : ConsoleUI<char>(3) {}

    array<shared_ptr<Player<char>>, 2> MemoryUI::setup_players()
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

    optional<Move<char>> MemoryUI::get_human_move(const Player<char>& player)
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


