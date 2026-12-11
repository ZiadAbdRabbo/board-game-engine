#ifndef SUS_BOARD_H
#define SUS_BOARD_H

#include "BoardGame_Framework.h"
#include <vector>

class SUS_Board : public bgf::Board<char> {
public:
    SUS_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    int get_points(char sym) const;
    bgf::Move<char> get_ai_move(char symbol) const;

private:
    int s_points = 0;
    int u_points = 0;

    int count_sus() const;
};
class SUS_AI_Player : public bgf::Player<char> {
public:
    SUS_AI_Player(std::string name, char symbol)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override {
        const auto* sus_board = dynamic_cast<const SUS_Board*>(get_board_ptr());
        if (!sus_board) {
            return std::nullopt;
        }
        bgf::Move<char> move = sus_board->get_ai_move(get_symbol());
        if (move.get_x() < 0 || move.get_y() < 0) {
            return std::nullopt;
        }
        return move;
    }
};

#endif