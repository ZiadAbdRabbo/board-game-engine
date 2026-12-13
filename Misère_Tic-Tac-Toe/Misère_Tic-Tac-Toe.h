#pragma once

#include "BoardGame_Framework.h"
#include "XO_Game.h"

class Misère_TicTacToe : public XOBoard
{
private:
    static constexpr char BLANK = ' ';

public:
    Misère_TicTacToe();
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class Misère_TicTacToeMinimax_Player: public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    Misère_TicTacToeMinimax_Player(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;

};

class Misère_TicTacToeUI: public XOConsoleUI {
public:
    Misère_TicTacToeUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};