#include "Numerical.Board.h"
#include <iostream>
using namespace std;


    Numerical_Board::Numerical_Board():bgf::Board<int >(3,3,0) {
    }
    bool Numerical_Board::update_board(const bgf::Move<int>& move)  {
        int x= move.get_x();
        int y= move.get_y();
        int num= move.get_symbol();
        if (!in_bounds(x,y)|| get_cell(x,y)!=0||num<1 || num>9) {
            return false;
        }
        for (int i=0; i<3;i++) {
            for (int j=0; j<3;j++) {
                if (get_cell(i,j)==num) {
                    return false;
                }
            }
        }
        if (n_moves% 2 ==0) {
            if (num% 2==0) {
                return false;
            }
        }
        else {
            if (num % 2!=0) {
                return false;
            }
        }
        board[x][y]= num;
        ++n_moves;
        return true;

    }
    std::vector<bgf::Move<int>>Numerical_Board::get_valid_moves(int symbol) const {
        std::vector<bgf::Move<int>> moves;
        if (symbol != 1 && symbol != 2) {
            return moves;

        }
        int start_num;
        if (symbol==1) {
            start_num=1;

        }
        else {
            start_num=2;
        }
        for (int num=start_num; num<=9; num+=2) {
            bool used=false;
            for (int i=0; i<3;i++) {
                for (int j=0; j<3;j++) {
                    if (get_cell(i,j)==num) {
                        used=true;
                        break;
                    }
                }


            }
            if (!used) {
                for (int i=0; i<3;i++) {
                    for (int j=0; j<3;j++) {
                        if (get_cell(i,j)==0) {
                            moves.emplace_back(i,j,num);
                        }
                    }
                }
            }
        }
        return moves;
    }


