#include "InfinityTTT.h"
#include <cstdlib>
#include <limits>

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard::update_board(const bgf::Move<char>& move)
{
    const int r = move.get_x();
    const int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] != BLANK) return false;

    if (move_history.size() == 6)
    {
        const auto [old_r, old_c] = move_history.front();
        board[old_r][old_c] = BLANK;
        move_history.pop_front();
    }

    board[r][c] = move.get_symbol();
    move_history.emplace_back(r, c);
    ++n_moves;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const
{
    const char s = player.get_symbol();
    auto line = [&](int r1, int c1, int r2, int c2, int r3, int c3)
    {
        return board[r1][c1] == s && board[r2][c2] == s && board[r3][c3] == s;
    };

    for (int i = 0; i < 3; ++i)
    {
        if (line(i, 0, i, 1, i, 2) || line(0, i, 1, i, 2, i)) return true;
    }
    return line(0, 0, 1, 1, 2, 2) || line(0, 2, 1, 1, 2, 0);
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const
{
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == BLANK) moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}

InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const std::array<char, 2> symbols{'X', 'O'};

    for (int i = 0; i < 2; ++i)
    {
        const std::string label = std::string("Player ") + symbols[i];
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN)
        {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        }
        else
        {
            if (type == bgf::PlayerType::AI)
                display_message("Smart AI is not available, using Random Computer.");
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    while (true)
    {
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-2): ";
        int r, c;
        if (std::cin >> r >> c)
        {
            return bgf::Move<char>(r, c, player.get_symbol());
        }
        if (std::cin.eof()) std::exit(0);

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
    }
}
