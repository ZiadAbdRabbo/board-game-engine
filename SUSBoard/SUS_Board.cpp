#include "SUS_Board.h"
#include <iostream>
using namespace std;

SUS_Board::SUS_Board() : bgf::Board<char>(3, 3, ' ') {
}

int SUS_Board::count_sus() const {
    int count = 0;

    for (int i = 0; i < 3; i++) {
        if (get_cell(i, 0) == 'S' && get_cell(i, 1) == 'U' && get_cell(i, 2) == 'S') {
            count++;
        }
        if (get_cell(0, i) == 'S' && get_cell(1, i) == 'U' && get_cell(2, i) == 'S') {
            count++;
        }
    }

    if (get_cell(0, 0) == 'S' && get_cell(1, 1) == 'U' && get_cell(2, 2) == 'S') {
        count++;
    }

    if (get_cell(0, 2) == 'S' && get_cell(1, 1) == 'U' && get_cell(2, 0) == 'S') {
        count++;
    }

    return count;
}

bool SUS_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (get_cell(x, y) != ' ') {
        return false;
    }
    if (sym != 'S' && sym != 'U') {
        return false;
    }

    int before = count_sus();
    board[x][y] = sym;
    ++n_moves;
    int after = count_sus();

    int gained = after - before;
    if (gained > 0) {
        if (sym == 'S') {
            s_points += gained;
        }
        else {
            u_points += gained;
        }
    }

    return true;
}

bool SUS_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (get_cell(x, y) == ' ') {
        return false;
    }

    char sym = get_cell(x, y);
    int before = count_sus();
    board[x][y] = ' ';
    --n_moves;
    int after = count_sus();

    int lost = before - after;
    if (lost > 0) {
        if (sym == 'S') {
            s_points -= lost;
        }
        else {
            u_points -= lost;
        }
    }

    return true;
}

std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (get_cell(i, j) == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

bool SUS_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves != 9) {
        return false;
    }

    if (player.get_symbol() == 'S') {
        if (s_points > u_points) {
            return true;
        }
        return false;
    }

    if (player.get_symbol() == 'U') {
        if (u_points > s_points) {
            return true;
        }
        return false;
    }

    return false;
}

bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    if (n_moves != 9) {
        return false;
    }
    if (s_points == u_points) {
        return true;
    }
    return false;
}

int SUS_Board::get_points(char sym) const {
    if (sym == 'S') {
        return s_points;
    }
    if (sym == 'U') {
        return u_points;
    }
    return 0;
}

bgf::Move<char> SUS_Board::get_ai_move(char symbol) const {
    std::vector<bgf::Move<char>> moves = get_valid_moves(symbol);
    if (moves.empty()) {
        return bgf::Move<char>(-1, -1, symbol);
    }

    SUS_Board* self = const_cast<SUS_Board*>(this);

    for (size_t i = 0; i < moves.size(); i++) {
        int before = self->get_points(symbol);
        if (self->update_board(moves[i])) {
            int after = self->get_points(symbol);
            self->undo_move(moves[i]);

            if (after > before) {
                return moves[i];
            }
        }
    }

    return moves[0];
}