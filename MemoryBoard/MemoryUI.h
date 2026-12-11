#ifndef MEMORY_UI_H
#define MEMORY_UI_H

#include "../SUSBoard/BoardGame_Framework.h"

class MemoryUI : public bgf::ConsoleUI<char>
{
public:
    MemoryUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};

#endif