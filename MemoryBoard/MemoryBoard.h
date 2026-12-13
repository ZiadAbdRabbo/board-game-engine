#ifndef MEMORYBOARD_H
#define MEMORYBOARD_H

#include <vector>
#include "../SUSBoard/BoardGame_Framework.h"

class MemoryBoard : public bgf::Board<char>
{
public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;

    
    bool is_win(char symbol) const;
    bool is_draw() const;

private:
    bool has_line(char symbol) const;
};

#endif
