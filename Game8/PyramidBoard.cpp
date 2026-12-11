#include "PyramidBoard.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <utility>
PyramidBoard::PyramidBoard(): bgf::Board<char>(3, 5, ' ') {
for (int i=0;i < 3; i++) {
    for (int j =0;j< 5; j++) {
        if ((i == 0&&j== 2) ||(i == 1 &&j>= 1 && j<= 3)||(i == 2 &&j>= 1 && j<= 4)) {
            board[i][j] = '0';
        }
        else {
            board[i][j] = '-';
        }
    }
}}
bool PyramidBoard::is_valid_cell(int x, int y) const {
    if (!in_bounds(x, y)) {
        return false;
    }
    if (x == 0) {
        if (y == 2) {
            return true;
        }
    }
    if (x == 1) {
        if (y >= 1 && y <= 3) {
            return true;
        }
    }
    return true;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_cell(x, y)) {
        return false;
    }
    if (symbol != 'X' && symbol != 'O') {
        return false;
    }
    if (board[x][y] != '0') {
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    return true;
}
bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!is_valid_cell(x, y)) {
        return false;
    }
    if (board[x][y] != symbol) {
        return false;
    }
    board[x][y] = '0';
    n_moves--;

    return true;
}
bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (!is_valid_cell(i, j))
                continue;
            if (board[i][j] != symbol)
                continue;
            if (is_valid_cell(i, j + 1) &&is_valid_cell(i, j + 2)) {
                if (board[i][j + 1] == symbol &&board[i][j + 2] == symbol)
                    return true;
                }
            if (is_valid_cell(i + 1, j) &&is_valid_cell(i + 2, j)) {
                if (board[i + 1][j] == symbol &&board[i + 2][j] == symbol) {
                    return true;
                }
            }
            if (is_valid_cell(i + 1, j + 1) &&is_valid_cell(i + 2, j + 2)) {
                if (board[i + 1][j + 1] == symbol &&board[i + 2][j + 2] == symbol)
                    return true;
            }
            if (is_valid_cell(i + 1, j - 1) &&is_valid_cell(i + 2, j - 2)) {
                if (board[i + 1][j - 1] == symbol &&board[i + 2][j - 2] == symbol)
                    return true;
                }
        }
    }
    return false;
}
bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<char>>PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}
std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') {
        return moves;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (is_valid_cell(i, j) &&board[i][j] == '0') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
PyramidMinimaxPlayer::PyramidMinimaxPlayer(std::string name, char symbol): bgf::Player<char>(std::move(name),symbol,bgf::PlayerType::AI) {
}
char PyramidMinimaxPlayer::get_opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
int PyramidMinimaxPlayer::minimax(bgf::Board<char>& sim_board,int depth,bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name,this->symbol,bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent",get_opponent_symbol(),bgf::PlayerType::HUMAN);
    if (sim_board.is_win(self_probe)) {
        return 10 - depth;
    }
    if (sim_board.is_win(opp_probe)) {
        return depth - 10;
    }
    if (sim_board.is_draw(self_probe)) {
        return 0;
    }
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move :sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score,minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move :sim_board.get_valid_moves(get_opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score,minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }

        return best_score;
    }
}
std::optional<bgf::Move<char>>PyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board =this->get_board_ptr();
    if (!board) {
        return std::nullopt;
    }
    std::unique_ptr<bgf::Board<char>> sim_board =board->clone();
    if (!sim_board) {
        return std::nullopt;
    }
    std::vector<bgf::Move<char>> candidates=sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) {
        return std::nullopt;
    }
    int best_score =std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move =std::nullopt;
    for (const auto& move : candidates) {
        sim_board->update_board(move);

        int score = minimax(*sim_board, 0, false);

        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
PyramidUI::PyramidUI(): bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2>PyramidUI::setup_players() {auto create_player =[this](const std::string& label, char symbol)-> std::shared_ptr<bgf::Player<char>> {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);
    switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<PyramidMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);
    }
};
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
std::optional<bgf::Move<char>>
PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n"<< player.get_name()<< " (" << player.get_symbol() << ")\n";
    std::cout << "Enter row and column:\n";
    while (true) {
        std::cout << "Row (0 to 2): ";
        if (!(std::cin >> x)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        std::cout << "Column: ";
        if (!(std::cin >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        bool valid =(x == 0 && y == 2)|| (x == 1 && y >= 1 && y <= 3) ||(x == 2 && y >= 0 && y <= 4);
        if (valid) {
            break;
        }
        std::cout << "Invalid pyramid position. Try again.\n";
    }
    return bgf::Move<char>(x,y,player.get_symbol());
}
