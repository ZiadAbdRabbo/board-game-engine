#include "FourInRow_Board.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

FourInARow_Board::FourInARow_Board() : bgf::Board<char>(6, 7, ' ') {
    srand(static_cast<unsigned int>(time(nullptr)));
}

int FourInARow_Board::find_empty_row(int col) const {
    if (col < 0 || col >= 7) {
        return -1;
    }

    for (int r = 5; r >= 0; r--) {
        if (get_cell(r, col) == ' ') {
            return r;
        }
    }

    return -1;
}

bool FourInARow_Board::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    int row = find_empty_row(col);
    char sym = move.get_symbol();

    if (row == -1 || sym == ' ') {
        return false;
    }

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInARow_Board::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();

    if (col < 0 || col >= 7) {
        return false;
    }

    for (int r = 0; r < 6; r++) {
        if (get_cell(r, col) != ' ') {
            if (get_cell(r, col) != move.get_symbol()) {
                return false;
            }
            board[r][col] = ' ';
            --n_moves;
            return true;
        }
    }

    return false;
}

std::vector<bgf::Move<char>> FourInARow_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int c = 0; c < 7; c++) {
        int r = find_empty_row(c);
        if (r != -1) {
            moves.emplace_back(r, c, symbol);
        }
    }

    return moves;
}

bool FourInARow_Board::has_four(char s) const {
    if (s == ' ') {
        return false;
    }

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            if (get_cell(r, c) == s && get_cell(r, c + 1) == s &&
                get_cell(r, c + 2) == s && get_cell(r, c + 3) == s) {
                return true;
            }
        }
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 7; c++) {
            if (get_cell(r, c) == s && get_cell(r + 1, c) == s &&
                get_cell(r + 2, c) == s && get_cell(r + 3, c) == s) {
                return true;
            }
        }
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
            if (get_cell(r, c) == s && get_cell(r + 1, c + 1) == s &&
                get_cell(r + 2, c + 2) == s && get_cell(r + 3, c + 3) == s) {
                return true;
            }
        }
    }

    for (int r = 3; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            if (get_cell(r, c) == s && get_cell(r - 1, c + 1) == s &&
                get_cell(r - 2, c + 2) == s && get_cell(r - 3, c + 3) == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARow_Board::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInARow_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != 42) {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    if (has_four(me) || has_four(opp)) {
        return false;
    }

    return true;
}

bgf::Move<char> FourInARow_Board::get_ai_move(char ai_symbol) {
    char opp_symbol = (ai_symbol == 'X') ? 'O' : 'X';
    std::vector<bgf::Move<char>> valid_moves = get_valid_moves(ai_symbol);

    if (valid_moves.empty()) {
        return bgf::Move<char>(-1, -1, ai_symbol);
    }

    for (const auto& m : valid_moves) {
        int r = m.get_x();
        int c = m.get_y();
        board[r][c] = ai_symbol;
        ++n_moves;
        bool win_now = has_four(ai_symbol);
        board[r][c] = ' ';
        --n_moves;

        if (win_now) {
            return m;
        }
    }

    for (const auto& m : valid_moves) {
        int r = m.get_x();
        int c = m.get_y();
        board[r][c] = opp_symbol;
        ++n_moves;
        bool opp_wins = has_four(opp_symbol);
        board[r][c] = ' ';
        --n_moves;

        if (opp_wins) {
            return m;
        }
    }
    int center_row = find_empty_row(3);
    if (center_row != -1) {
        return bgf::Move<char>(center_row, 3, ai_symbol);
    }

    int idx = rand() % static_cast<int>(valid_moves.size());
    return valid_moves[idx];
}