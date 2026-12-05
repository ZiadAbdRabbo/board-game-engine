#ifndef NUMERICAL_BOARD_H
#define NUMERICAL_BOARD_H

#include "BoardGame_Framework.h"
#include <vector>

class Numerical_Board : public bgf::Board<int> {
public:
    Numerical_Board();

    bool update_board(const bgf::Move<int>& move) override;

    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const;
};

#endif