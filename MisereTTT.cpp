#include "MisereTTT.h"
#include <algorithm>
#include <cstdlib>
#include <limits>


MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::update_board(const bgf::Move<char>& move)
{
    const int r = move.get_x();
    const int c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] != BLANK) return false;

    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MisereBoard::has_line(char s) const
{
    auto line = [&](int r1, int c1, int r2, int c2, int r3, int c3)
    {
        return board[r1][c1] == s && board[r2][c2] == s && board[r3][c3] == s;
    };
    for (int i = 0; i < 3; ++i)
        if (line(i, 0, i, 1, i, 2) || line(0, i, 1, i, 2, i)) return true;
    return line(0, 0, 1, 1, 2, 2) || line(0, 2, 1, 1, 2, 0);
}

bool MisereBoard::is_win(const bgf::Player<char>&) const { return false; }


bool MisereBoard::is_lose(const bgf::Player<char>& player) const
{
    return has_line(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !has_line(player.get_symbol());
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == BLANK) moves.emplace_back(r, c, symbol);
    return moves;
}

namespace
{
    using Grid = std::array<char, 9>;
    constexpr char BL = ' ';
    constexpr int LINES[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};

    bool makes_line(const Grid& g, char p)
    {
        for (auto& l : LINES)
            if (g[l[0]] == p && g[l[1]] == p && g[l[2]] == p) return true;
        return false;
    }


    int negamax(Grid& g, char cur, char other, int ply, int alpha, int beta)
    {
        int best = -1000;
        bool any = false;

        for (int i = 0; i < 9; ++i)
        {
            if (g[i] != BL) continue;
            any = true;

            g[i] = cur;
            int v;
            if (makes_line(g, cur))
                v = -100 + ply;
            else
                v = -negamax(g, other, cur, ply + 1, -beta, -alpha);
            g[i] = BL;

            best = std::max(best, v);
            alpha = std::max(alpha, v);
            if (alpha >= beta) break;
        }
        return any ? best : 0;
    }
}

std::optional<bgf::Move<char>> MisereAIPlayer::choose_move()
{
    const bgf::Board<char>* b = get_board_ptr();
    if (!b) return std::nullopt;

    const char me  = get_symbol();
    const char opp = (me == 'X') ? 'O' : 'X';

    Grid g;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            g[r * 3 + c] = b->get_cell(r, c);

    int best_val = -1000;
    std::vector<int> best_moves;

    for (int i = 0; i < 9; ++i)
    {
        if (g[i] != BL) continue;

        g[i] = me;
        int v;
        if (makes_line(g, me)) v = -100;
        else v = -negamax(g, opp, me, 1, -1000, 1000);
        g[i] = BL;

        if (v > best_val) { best_val = v; best_moves = { i }; }
        else if (v == best_val) best_moves.push_back(i);
    }
    if (best_moves.empty()) return std::nullopt;


    std::uniform_int_distribution<int> d(0, (int)best_moves.size() - 1);
    const int idx = best_moves[d(rng)];
    return bgf::Move<char>(idx / 3, idx % 3, me);
}


MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const std::array<char, 2> symbols{ 'X', 'O' };

    for (int i = 0; i < 2; ++i)
    {
        const std::string label = std::string("Player ") + symbols[i];
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<MisereAIPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    while (true)
    {
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-2): ";
        int r, c;
        if (std::cin >> r >> c)
            return bgf::Move<char>(r, c, player.get_symbol());
        if (std::cin.eof()) std::exit(0);

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
    }
}
