#pragma once
#include <array>
#include <memory>
#include <optional>
#include <string>
#include "BoardGame_Framework.h"
#include "SUS_Board.h"

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players();
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    std::optional<bgf::Move<char>> get_ai_move(const bgf::Player<char>& player);
};