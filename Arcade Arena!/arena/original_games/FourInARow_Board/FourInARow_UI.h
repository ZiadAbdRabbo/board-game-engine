#ifndef FOURINAROW_UI_H
#define FOURINAROW_UI_H

#include "../SUSBoard/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif