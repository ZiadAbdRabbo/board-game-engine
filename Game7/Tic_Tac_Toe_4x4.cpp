#include "Tic_Tac_Toe_4X4.h"
#include"BoardGame_Framework.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <utility>
#include <memory>
#include <optional>
TicTacToe_4x4::TicTacToe_4x4():bgf::Board<char>(4, 4, '0') {
    board[0][0]='O';
    board[0][1]='X';
    board[0][2]='O';
    board[0][3]='X';
    board[3][0]='X';
    board[3][1]='O';
    board[3][2]='X';
    board[3][3]='O';
}
bool TicTacToe_4x4::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!move.get_origin()) {
        return false;
    }
    int initial_x = move.get_from_x().value();
    int initial_y = move.get_from_y().value();
    if (!in_bounds(initial_x, initial_y) || !in_bounds(x, y)) {
        return false;
    }
    if (symbol != 'X'&&symbol != 'O') {
        return false;
    }
    if (get_cell(x, y) != '0') {
        return false;
    }
    if (get_cell(initial_x, initial_y) != symbol) {
        return false;
    }
    if (!((x == initial_x &&(y == initial_y + 1  ||y == initial_y - 1))||(y == initial_y &&(x == initial_x + 1 || x == initial_x - 1)))) {
        return false;
    }
    board[x][y] = symbol;
    board[initial_x][initial_y] = '0';
    n_moves++;
    return true;
}
bool TicTacToe_4x4::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    for (int i = 0;i < 4; i++) {
        for (int j=0;j < 4; j++) {
            if (j+2<4 &&board[i][j] == symbol &&board[i][j + 1] == symbol &&board[i][j + 2] == symbol) {return true;
            }
            if (i+2<4 &&board[i][j] == symbol &&board[i + 1][j] == symbol &&board[i + 2][j] == symbol) {return true;
            }
            if (i+2 < 4 && j + 2 < 4 &&board[i][j] == symbol &&board[i + 1][j + 1] == symbol &&board[i + 2][j + 2] == symbol) {
                return true;
            }

            if (i + 2 < 4 && j - 2 >= 0 &&board[i][j] == symbol &&board[i + 1][j - 1] == symbol &&board[i + 2][j - 2] == symbol) {
                return true;
            }
        }
    }
    return false;
}
bool TicTacToe_4x4::is_draw(const bgf::Player<char>& player) const {
    std::vector<bgf::Move<char>> x_moves = get_valid_moves('X');
    std::vector<bgf::Move<char>> o_moves = get_valid_moves('O');
    if (x_moves.empty() && o_moves.empty()) {
        return true;
    }
    return false;
}


std::unique_ptr<bgf::Board<char>> TicTacToe_4x4::clone() const {
    return std::make_unique<TicTacToe_4x4>(*this);
}
std::vector<bgf::Move<char>> TicTacToe_4x4::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol!= 'X' && symbol != 'O') {
        return moves;
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == symbol) {
                if (i > 0 && board[i - 1][j] == '0') {
                    moves.emplace_back(i - 1, j, symbol, i, j);}
                if (i < 3 && board[i + 1][j] == '0') {
                    moves.emplace_back(i + 1, j, symbol, i, j);}
                if (j > 0 && board[i][j - 1] == '0') {
                    moves.emplace_back(i, j - 1, symbol, i, j);}
                if (j < 3 && board[i][j + 1] == '0') {
                    moves.emplace_back(i, j + 1, symbol, i, j);}
            }
        }
    }
    return moves;
}

bool TicTacToe_4x4::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!move.get_origin()) {
        return false;
    }
    int initial_x = move.get_from_x().value();
    int initial_y = move.get_from_y().value();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y) || !in_bounds(initial_x, initial_y)) {
        return false;
    }
    if (board[x][y] != symbol || board[initial_x][initial_y] != '0') {
        return false;
    }
    board[initial_x][initial_y] = symbol;
    board[x][y] = '0';
    n_moves--;
    return true;
}
TicTacToe_4x4_Minimax::TicTacToe_4x4_Minimax(std::string name, char symbol):bgf::Player<char>(std::move(name),symbol,bgf::PlayerType::AI)
{}
char TicTacToe_4x4_Minimax::get_opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
int TicTacToe_4x4_Minimax::minimax(bgf::Board<char>& sim_board,int depth,bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent",get_opponent_symbol(),bgf::PlayerType::HUMAN);
    if (sim_board.is_win(self_probe))
        return 10 - depth;
    if (sim_board.is_win(opp_probe))
        return depth - 10;
    if (sim_board.is_draw(self_probe))
        return 0;
    if (depth >= 5 ){ return 0;}
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score,minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move :sim_board.get_valid_moves(get_opponent_symbol())) {
            sim_board.update_board(move);{}
            best_score = std::min(best_score,minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
std::optional<bgf::Move<char>>
TicTacToe_4x4_Minimax::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board)
        return std::nullopt;
    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;
    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;
     int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;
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
TicTacToe_4x4_UI::TicTacToe_4x4_UI(): bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
TicTacToe_4x4_UI::setup_players() {
    auto create_player = [this](const std::string& label,char symbol)-> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<TicTacToe_4x4_Minimax>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player O", 'O'),
        create_player("Player X", 'X')
    };
}
std::optional<bgf::Move<char>>
TicTacToe_4x4_UI::get_human_move(const bgf::Player<char>& player) {
    int initial_x, initial_y;
    int x, y;
    std::cout << "\n" << player.get_name()<< " (" << player.get_symbol() << ")\n";
    std::cout << "Enter the initial row and column (0 to 3): ";
    while (!(std::cin >> initial_x >> initial_y) ||initial_x < 0 || initial_x > 3||initial_y < 0 || initial_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        std::cout << "Invalid position. Enter two numbers from 0 to 3: ";}
    std::cout << "Enter the destination row and column (0 to 3): ";
    while (!(std::cin >> x >> y) ||x < 0 || x > 3&&y < 0 || y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        std::cout << "Invalid position. Enter two numbers from 0 to 3: ";}
    return bgf::Move<char>(x, y,player.get_symbol(),initial_x,initial_y);
}