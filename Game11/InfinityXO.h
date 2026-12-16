#pragma once
#include "../SUSBoard/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <array>
#include <utility>

using namespace std;

class InfinityBoard : public bgf::Board<char> {
private:
    vector<pair<int, int>> x_moves;
    vector<pair<int, int>> o_moves;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityUI : public bgf::ConsoleUI<char> {
public:
    InfinityUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};