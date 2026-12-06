
#pragma once

#include "BoardGame_Framework.h"
#include <vector>

class MemoryBoard : public bgf::Board<char> {
public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    std::vector<std::vector<char>> get_display_matrix() const override;

    // Ziad
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
};