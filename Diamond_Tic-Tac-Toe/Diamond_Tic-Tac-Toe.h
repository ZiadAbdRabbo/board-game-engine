#pragma once
#include "BoardGame_Framework.h"

class Diamond_TicTacToe : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr char INVALID = '#';

    int last_row = -1;
    int last_col = -1;

    bool is_Playable_Cell(int row, int col) const;
    int count_line(int row, int col, int dr, int dc, char symbol) const;
public:
    Diamond_TicTacToe();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class Diamond_tictactoeMiniMaxPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board,int depth,bool is_maximizing,int alpha,int beta) const;

    int last_row = -1;
    int lat_col = -1;
public:
    Diamond_tictactoeMiniMaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class Diamond_tictactoeUI : public bgf::ConsoleUI<char>
{
public:
    Diamond_tictactoeUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};