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
        if (symbol == 1) {
            start_num = 1;

        }
        else {
            start_num = 2;
        }
        for (int num = start_num; num <= 9; num += 2) {
            bool used = false;
            for (int i = 0; i < 3;i++) {
                for (int j = 0; j < 3;j++) {
                    if (get_cell(i, j) == num) {
                        used = true;
                        break;
                    }
                }


            }
            if (!used) {
                for (int i = 0; i < 3;i++) {
                    for (int j = 0; j < 3;j++) {
                        if (get_cell(i, j) == 0) {
                            moves.emplace_back(i, j, num);
                        }
                    }
                }
            }
        }
        return moves;
    }
    bool Numerical_Board::sum_is_15(int a, int b, int c) const {
        if (a == 0) {
            return false;
        }
        if (b == 0) {
            return false;
        }
        if (c == 0) {
            return false;
        }
        int sum = a + b + c;
        if (sum == 15) {
            return true;
        }
        return false;
    }

    bool Numerical_Board::is_win(const bgf::Player<int>& player) const {
        (void)player;

        for (int i = 0; i < 3; i++) {
            if (sum_is_15(get_cell(i, 0), get_cell(i, 1), get_cell(i, 2))) {
                return true;
            }
            if (sum_is_15(get_cell(0, i), get_cell(1, i), get_cell(2, i))) {
                return true;
            }
        }

        if (sum_is_15(get_cell(0, 0), get_cell(1, 1), get_cell(2, 2))) {
            return true;
        }

        if (sum_is_15(get_cell(0, 2), get_cell(1, 1), get_cell(2, 0))) {
            return true;
        }

        return false;
    }

    bool Numerical_Board::is_draw(const bgf::Player<int>& player) const {
        if (n_moves != 9) {
            return false;
        }
        if (is_win(player)) {
            return false;
        }
        return true;
    }