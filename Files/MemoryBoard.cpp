#include "MemoryBoard.h"
using namespace std;

MemoryBoard::MemoryBoard(): bgf::Board<char>(3, 3, ' ') 
{

}

bool MemoryBoard::update_board(const bgf::Move<char>& move)
{
    //boundries
    //only x and o allowed
    //store in real board

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(symbol != 'X' && symbol != 'O')
    {
        return false;
    }

    if(!in_bounds(x,y))
    {
        return false;
    }

    if(board[x][y] != ' ')
    {
        return false;
    }

    board[x][y] = symbol;

    n_moves++;

    return true;

}

vector<vector<char>> MemoryBoard::get_display_matrix() const
{
    //display empty baord
    vector<vector<char>> HiddenBoard(3, vector<char>(3, ' '));
    
    for(int i=0; i<3; i++)
    {
        for(int j =0; j<3; j++)
        {
            if(board[i][j] != ' ')
            {
                HiddenBoard[i][j] = '?';
            }
        }
    }
    return HiddenBoard;
}