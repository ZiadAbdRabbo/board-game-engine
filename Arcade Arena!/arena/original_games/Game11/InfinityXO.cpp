#include "InfinityXO.h"
#include <iostream>
#include <limits>
#include <utility>

using namespace std;

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, ' ') {}
bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (symbol != 'X'&& symbol != 'O') {
        return false;
    }
    if (board[x][y] != ' ') {
        return false;
    }

    vector<pair<int, int>>& history = (symbol == 'X') ? x_moves : o_moves;

    if (history.size() == 3) {
        pair<int, int> oldest = history[0];
        history.erase(history.begin());
        board[oldest.first][oldest.second] = ' ';
    }

    board[x][y] = symbol;
    history.push_back({ x,y});
    n_moves++;
    return true;
}
bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
        if (board[0][i]== symbol && board[1][i] == symbol && board[2][i] == symbol) {
            return true;
        }
    }
    if (board[0][0]== symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2]== symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }
    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}


vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') {
        return moves;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

InfinityUI::InfinityUI() :bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> InfinityUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> InfinityUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << ")" << endl;
    cout << "Enter row and column (0 to 2): ";
    while (!(cin >> x >> y)  ||x < 0 || x > 2 || y < 0  ||y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid position. Enter two numbers from 0 to 2: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}