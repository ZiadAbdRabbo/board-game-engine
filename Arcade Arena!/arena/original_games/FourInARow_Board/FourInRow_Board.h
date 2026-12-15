#ifndef FOURINAROW_BOARD_H
#define FOURINAROW_BOARD_H

#include "../SUSBoard/BoardGame_Framework.h"
#include <optional>
#include <string>
#include <vector>

class FourInARow_Board : public bgf::Board<char> {
public:
    FourInARow_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    bgf::Move<char> get_ai_move(char ai_symbol);

private:
    int find_empty_row(int col) const;
    bool has_four(char s) const;
};

class FourInARow_AI_Player : public bgf::Player<char> {
public:
    FourInARow_AI_Player(std::string name, char symbol)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override {
        auto* board_ptr = const_cast<FourInARow_Board*>(
            dynamic_cast<const FourInARow_Board*>(get_board_ptr())
            );
        if (!board_ptr) {
            return std::nullopt;
        }

        bgf::Move<char> move = board_ptr->get_ai_move(get_symbol());
        if (move.get_x() < 0 || move.get_y() < 0) {
            return std::nullopt;
        }

        return move;
    }
};

#endif