#ifndef NUMERICAL_BOARD_H
#define NUMERICAL_BOARD_H

#include "../SUSBoard/BoardGame_Framework.h"
#include <vector>

class Numerical_Board : public bgf::Board<int> {
public:
    Numerical_Board();

    bool update_board(const bgf::Move<int>& move) override;

    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
private:
    bool sum_is_15(int a, int b, int c) const;
};

#endif