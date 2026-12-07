#include "MemoryBoard.h"
using namespace std;

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ')
{
}

bool MemoryBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O') return false;
    if (!in_bounds(x, y)) return false;
    if (board[x][y] != ' ') return false;

    board[x][y] = symbol;   
    n_moves++;
    return true;
}

bool MemoryBoard::has_line(char s) const
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true; 
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true; 
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;   
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;    
    return false;
}

bool MemoryBoard::is_win(char symbol) const { return has_line(symbol); }

bool MemoryBoard::is_draw() const
{
    return n_moves == 9 && !has_line('X') && !has_line('O');
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const
{
    return has_line(player.get_symbol());
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const
{
    (void)player;
    return is_draw();
}


vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                moves.emplace_back(i, j, symbol);
    return moves;
}


vector<vector<char>> MemoryBoard::get_display_matrix() const
{
    vector<vector<char>> hidden(3, vector<char>(3, ' '));
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != ' ')
                hidden[i][j] = '?';
    return hidden;
}
