#pragma once
#include "../SUSBoard/BoardGame_Framework.h"
#include <limits>
#include <memory>
#include <array>
#include <string>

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