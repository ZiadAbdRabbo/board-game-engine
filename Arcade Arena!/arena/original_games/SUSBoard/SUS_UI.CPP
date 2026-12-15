#include "SUS_UI.h"
#include "SUS_Board.h"
#include <iostream>
#include <limits>

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<SUS_AI_Player>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;

    std::cout << "\n" << player.get_name() << ", enter row (0-2) and col (0-2): ";
    while (!(std::cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2) and col (0-2): ";
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_ai_move(const bgf::Player<char>& player) {
    const auto* board = dynamic_cast<const SUS_Board*>(player.get_board_ptr());
    if (!board) {
        return std::nullopt;
    }
    bgf::Move<char> move = board->get_ai_move(player.get_symbol());
    if (move.get_x() < 0 || move.get_y() < 0) {
        return std::nullopt;
    }
    return move;
}