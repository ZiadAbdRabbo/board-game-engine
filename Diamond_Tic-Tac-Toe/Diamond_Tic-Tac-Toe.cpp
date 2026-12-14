#include "Diamond_Tic-Tac-Toe.h"

Diamond_TicTacToe::Diamond_TicTacToe(): bgf::Board<char>(5, 5, BLANK)
{
    for(int i=0; i<5; i++)
    {
        for(int j=0; j<5; j++)
        {
            if(abs(i-2)+abs(j-2)>2)
            {
                board[i][j] = '#';
            }
        }
    }
}

bool Diamond_TicTacToe::update_board(const bgf::Move<char>& move) 
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int Diamond_TicTacToe::count_line(int row, int col, int dr, int dc, char symbol) const
{
    int count = 0;

    while (row >= 0 && row < 5 && col >= 0 && col < 5 && board[row][col] == symbol)
    {
        count++;
        row += dr;
        col += dc;
    }
    return count;
}

bool Diamond_TicTacToe::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == INVALID) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Diamond_TicTacToe::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (board[row][col] != symbol)
                continue;

            int counts[4];

            for (int i = 0; i < 4; i++)
            {
                int dr = directions[i][0];
                int dc = directions[i][1];

                counts[i] = 1;

                counts[i] += count_line(
                    row + dr, col + dc, dr, dc, symbol
                );

                counts[i] += count_line(
                    row - dr, col - dc, -dr, -dc, symbol
                );
            }

            for (int i = 0; i < 4; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    if (i != j && counts[i] >= 3 && counts[j] >= 4)
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Diamond_TicTacToe::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Diamond_TicTacToe::clone() const 
{
    return std::make_unique<Diamond_TicTacToe>(*this);
}

std::vector<bgf::Move<char>> Diamond_TicTacToe::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(13 - n_moves);

    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) 
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

//======AI Player======//

Diamond_tictactoeMiniMaxPlayer::Diamond_tictactoeMiniMaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


char Diamond_tictactoeMiniMaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}


int Diamond_tictactoeMiniMaxPlayer::minimax(bgf::Board<char>& sim_board,int depth,bool is_maximizing,int alpha,int beta) const
{
    bgf::Player<char> self_probe(
        this->name, this->symbol, bgf::PlayerType::AI
    );

    bgf::Player<char> opp_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN
    );

    if (sim_board.is_win(self_probe))
        return 10 - depth;

    if (sim_board.is_win(opp_probe))
        return depth - 10;

    if (sim_board.is_draw(self_probe))
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board, depth + 1, false, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board, depth + 1, true, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}


std::optional<bgf::Move<char>> Diamond_tictactoeMiniMaxPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates)
    {
        sim_board->update_board(move);

        int score = minimax(
            *sim_board, 0, false, alpha, beta
        );

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }

        alpha = std::max(alpha, best_score);
    }

    return best_move;
}


//======Ui======//

Diamond_tictactoeUI::Diamond_tictactoeUI(): bgf::ConsoleUI<char>(3)
{

}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Diamond_tictactoeUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Diamond_tictactoeMiniMaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Diamond_tictactoeUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4 in empty cells): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two valid numbers ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}