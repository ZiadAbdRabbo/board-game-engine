#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <unordered_set>

using namespace bgf;

class BaseUI : public ConsoleUI<char> {
protected:
    virtual std::shared_ptr<Player<char>> make_ai(const std::string& name, char symbol) = 0;

    static bool read_int(int& value) {
        if (std::cin >> value) return true;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }

public:
    BaseUI(int width = 3) : ConsoleUI<char>(width) {}

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };

        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(name);

            if (type == PlayerType::HUMAN)
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
            else if (type == PlayerType::RANDOM)
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            else
                players[i] = make_ai(name, symbols[i]);
        }
        return players;
    }
};
#include <algorithm>
#include <cctype>
#include <fstream>
#include <unordered_set>

using Dictionary = std::unordered_set<std::string>;

inline std::shared_ptr<Dictionary> load_dictionary(const std::string& path) {
    auto dict = std::make_shared<Dictionary>();
    std::ifstream file(path);
    if (!file) return nullptr;
    std::string w;
    while (file >> w) {
        if (w.size() != 3) continue;
        bool ok = true;
        for (char& ch : w) {
            if (!std::isalpha((unsigned char)ch)) { ok = false; break; }
            ch = (char)std::toupper((unsigned char)ch);
        }
        if (ok) dict->insert(w);
    }
    return dict;
}

class WordBoard : public Board<char> {
    std::shared_ptr<const Dictionary> dict;
    bool word_formed = false;

    static constexpr bool ALLOW_REVERSE = true;

    bool is_word(int x1, int y1, int x2, int y2, int x3, int y3) const {
        std::string w{ board[x1][y1], board[x2][y2], board[x3][y3] };
        if (w.find(' ') != std::string::npos) return false;
        if (dict->count(w)) return true;
        if (ALLOW_REVERSE) {
            std::reverse(w.begin(), w.end());
            return dict->count(w) > 0;
        }
        return false;
    }

    bool any_word_on_board() const {
        for (int i = 0; i < 3; ++i) {
            if (is_word(i, 0, i, 1, i, 2)) return true; 
            if (is_word(0, i, 1, i, 2, i)) return true; 
        }
        return is_word(0, 0, 1, 1, 2, 2) || is_word(0, 2, 1, 1, 2, 0);
    }

public:
    WordBoard(std::shared_ptr<const Dictionary> d) : Board<char>(3, 3, ' '), dict(d) {}

    bool forms_word() const { return word_formed; }

    bool update_board(const Move<char>& m) override {
        int x = m.get_x(), y = m.get_y();
        char s = (char)std::toupper((unsigned char)m.get_symbol());
        if (word_formed || !in_bounds(x, y) || board[x][y] != ' ') return false;
        if (s < 'A' || s > 'Z') return false;
        board[x][y] = s;
        ++n_moves;
        if (any_word_on_board()) word_formed = true;
        return true;
    }

    bool is_win(const Player<char>&) const override { return word_formed; }
    bool is_draw(const Player<char>&) const override { return !word_formed && n_moves >= 9; }

    std::unique_ptr<Board<char>> clone() const override {
        return std::make_unique<WordBoard>(*this);
    }

    std::vector<Move<char>> get_valid_moves(char) const override {
        std::vector<Move<char>> moves;
        if (word_formed) return moves;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == ' ')
                    for (char c = 'A'; c <= 'Z'; ++c) moves.emplace_back(i, j, c);
        return moves;
    }
};


class WordSmartPlayer : public Player<char> {
    std::mt19937 rng{ std::random_device{}() };

public:
    WordSmartPlayer(const std::string& name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}

    std::optional<Move<char>> choose_move() override {
        auto* b = static_cast<const WordBoard*>(get_board_ptr());
        if (!b) return std::nullopt;

        auto moves = b->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;
        std::shuffle(moves.begin(), moves.end(), rng);

        std::vector<Move<char>> safe;
        for (const auto& m : moves) {
            auto c1 = b->clone();
            c1->update_board(m);
            auto* b1 = static_cast<WordBoard*>(c1.get());
            if (b1->forms_word()) return m;               

            bool opponent_can_win = false;
            for (const auto& r : b1->get_valid_moves(symbol)) {
                auto c2 = b1->clone();
                c2->update_board(r);
                if (static_cast<WordBoard*>(c2.get())->forms_word()) { opponent_can_win = true; break; }
            }
            if (!opponent_can_win) safe.push_back(m);
        }
        if (!safe.empty()) return safe.front();
        return moves.front();
    }
};

class WordUI : public BaseUI {
protected:
    std::shared_ptr<Player<char>> make_ai(const std::string& name, char symbol) override {
        return std::make_shared<WordSmartPlayer>(name, symbol);
    }

public:
    WordUI() : BaseUI(3) {}

    std::optional<Move<char>> get_human_move(const Player<char>& player) override {
        std::cout << player.get_name() << " - enter row, column (0-2) and a letter (e.g. 0 1 C): ";
        int r, c;
        char letter;
        if (!read_int(r) || !read_int(c)) return std::nullopt;
        if (!(std::cin >> letter) || !std::isalpha((unsigned char)letter)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return Move<char>(r, c, (char)std::toupper((unsigned char)letter));
    }
};
