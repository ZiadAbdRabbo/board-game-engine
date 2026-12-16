#pragma once
#include "BoardGame_Framework.h"
#include "../Word Tic-tac-toe/BaseUI.h"
#include <algorithm>
#include <climits>
#include <random>
#include <optional>
#include <vector>
#include <memory>
#include <string>

using namespace bgf;

class FivebyFive_Tic_Tac_Toe : public Board<char> {
public:
    static constexpr int N = 5;
    static constexpr int MAX_MOVES = 24;

    FivebyFive_Tic_Tac_Toe() : Board<char>(N, N, ' ') {}

    static char other(char s) { return s == 'X' ? 'O' : 'X'; }

    bool finished() const { return n_moves >= MAX_MOVES; }

    bool update_board(const Move<char>& m) override {
        int x = m.get_x(), y = m.get_y();
        char s = m.get_symbol();
        if (finished()||  !in_bounds(x, y) || board[x][y] != ' ') return false;
        if (s != 'X' && s != 'O') return false;
        board[x][y] = s;
        ++n_moves;
        return true;
    }

    int count_sequences(char s) const {
        static const int dirs[4][2] = { {0,1}, {1,0}, {1,1}, {1,-1} };
        int count = 0;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                for (auto& d : dirs) {
                    int ex = i + 2 * d[0], ey = j + 2 * d[1];
                    if (!in_bounds(ex, ey)) continue;
                    if (board[i][j] == s &&
                        board[i + d[0]][j + d[1]] == s &&
                        board[ex][ey] == s)
                        ++count;
                }
        return count;
    }

    bool is_win(const Player<char>& p) const override {
        if (!finished()) return false;
        char s = p.get_symbol();
        return count_sequences(s) > count_sequences(other(s));
    }

    bool is_lose(const Player<char>& p) const override {
        if (!finished()) return false;
        char s = p.get_symbol();
        return count_sequences(s) < count_sequences(other(s));
    }

    bool is_draw(const Player<char>& p) const override {
        if (!finished()) return false;
        char s = p.get_symbol();
        return count_sequences(s) == count_sequences(other(s));
    }

    std::unique_ptr<Board<char>> clone() const override {
        return std::make_unique<FivebyFive_Tic_Tac_Toe>(*this);
    }

    std::vector<Move<char>> get_valid_moves(char symbol) const override {
        std::vector<Move<char>> moves;
        if (finished()) return moves;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        return moves;
    }
};

class FiveSmartPlayer : public Player<char> {
    std::mt19937 rng{ std::random_device{}() };

public:
    FiveSmartPlayer(const std::string& name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}

    std::optional<Move<char>> choose_move() override {
        auto* b = static_cast<const FivebyFive_Tic_Tac_Toe*>(get_board_ptr());
        if (!b) return std::nullopt;

        auto moves = b->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        char me = symbol, opp = FivebyFive_Tic_Tac_Toe::other(me);
        int bestScore = INT_MIN;
        std::vector<Move<char>> best;

        for (const auto& m : moves) {
            auto c1 = b->clone();
            c1->update_board(m);
            auto* b1 = static_cast<FivebyFive_Tic_Tac_Toe*>(c1.get());

            int worst = INT_MAX;
            auto replies = b1->get_valid_moves(opp);
            if (replies.empty()) {
                worst = b1->count_sequences(me) - b1->count_sequences(opp);
            } else {
                for (const auto& r : replies) {
                    auto c2 = b1->clone();
                    c2->update_board(r);
                    auto* b2 = static_cast<FivebyFive_Tic_Tac_Toe*>(c2.get());
                    worst = std::min(worst, b2->count_sequences(me) - b2->count_sequences(opp));
                }
            }
            if (worst > bestScore) { bestScore = worst; best.clear(); }
            if (worst == bestScore) best.push_back(m);
        }
        std::uniform_int_distribution<int> dist(0, (int)best.size() - 1);
        return best[dist(rng)];
    }
};
class FiveUI : public BaseUI {
protected:
    std::shared_ptr<Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<FiveSmartPlayer>(name, symbol);
    }

public:
    FiveUI() : BaseUI(3) {}

    std::optional<Move<char>> get_human_move(const Player<char>& player) override {
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << ") - enter row and column (0-4): ";
        int r, c;
        if (!read_int(r) || !read_int(c)) return std::nullopt;
        return Move<char>(r, c, player.get_symbol());
    }
};