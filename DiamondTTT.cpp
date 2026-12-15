#include "DiamondTTT.h"
#include <algorithm>
#include <limits>


namespace
{
    using Grid = std::array<char, 25>;
    constexpr char BL = ' ';


    struct Window { int len; int dir; int c[4]; };

    const std::vector<Window>& windows()
    {
        static const std::vector<Window> W = []
        {
            std::vector<Window> v;
            const int DR[4] = { 0, 1, 1, 1 };
            const int DC[4] = { 1, 0, 1, -1 };
            for (int len = 3; len <= 4; ++len)
                for (int d = 0; d < 4; ++d)
                    for (int r = 0; r < 5; ++r)
                        for (int c = 0; c < 5; ++c)
                        {
                            Window w{ len, d, {0, 0, 0, 0} };
                            bool ok = true;
                            for (int k = 0; k < len && ok; ++k)
                            {
                                const int rr = r + k * DR[d], cc = c + k * DC[d];
                                if (!diamond_valid(rr, cc)) ok = false;
                                else w.c[k] = rr * 5 + cc;
                            }
                            if (ok) v.push_back(w);
                        }
            return v;
        }();
        return W;
    }


    bool wins(const Grid& g, char p)
    {
        bool h3[4] = {}, h4[4] = {};
        for (const auto& w : windows())
        {
            bool all = true;
            for (int k = 0; k < w.len; ++k)
                if (g[w.c[k]] != p) { all = false; break; }
            if (all) (w.len == 3 ? h3 : h4)[w.dir] = true;
        }
        for (int a = 0; a < 4; ++a)
            for (int b = 0; b < 4; ++b)
                if (a != b && h3[a] && h4[b]) return true;
        return false;
    }

    // ======================= Smart AI =======================
    // Approximate evaluation from the point of view of 'me'
    int heuristic(const Grid& g, char me, char opp)
    {
        static const int T3[4] = { 0, 1, 6, 40 };
        static const int T4[5] = { 0, 1, 4, 15, 60 };
        int score = 0;
        for (const auto& w : windows())
        {
            int m = 0, o = 0;
            for (int k = 0; k < w.len; ++k)
            {
                if (g[w.c[k]] == me) ++m;
                else if (g[w.c[k]] == opp) ++o;
            }
            const int* T = (w.len == 3) ? T3 : T4;
            if (o == 0) score += T[m];   // window still open for me
            if (m == 0) score -= T[o];   // window still open for the opponent
        }
        return score;
    }


    const std::vector<int>& move_order()
    {
        static const std::vector<int> O = []
        {
            std::vector<int> v;
            for (int i = 0; i < 25; ++i) v.push_back(i);
            std::sort(v.begin(), v.end(), [](int a, int b)
            {
                auto d = [](int i) { return std::abs(i / 5 - 2) + std::abs(i % 5 - 2); };
                return d(a) < d(b);
            });
            return v;
        }();
        return O;
    }


    int negamax(Grid& g, char cur, char oth, int depth, int alpha, int beta)
    {
        if (depth == 0) return heuristic(g, cur, oth);

        int best = -100000;
        bool any = false;
        for (int i : move_order())
        {
            if (g[i] != BL) continue;
            any = true;

            g[i] = cur;
            const int v = wins(g, cur) ? 10000 + depth
                                       : -negamax(g, oth, cur, depth - 1, -beta, -alpha);
            g[i] = BL;

            best = std::max(best, v);
            alpha = std::max(alpha, v);
            if (alpha >= beta) break;   // prune
        }
        return any ? best : 0;   // no moves = draw
    }
}


DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, BLANK)
{
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
        {
            if (diamond_valid(r, c)) ++total_cells;
            else board[r][c] = '#';   // cell outside the shape
        }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    const int r = move.get_x(), c = move.get_y();
    if (!in_bounds(r, c) || !diamond_valid(r, c) || board[r][c] != BLANK) return false;

    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    Grid g;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            g[r * 5 + c] = board[r][c];
    return wins(g, player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == total_cells && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == BLANK) moves.emplace_back(r, c, symbol);
    return moves;
}

// ======================= AI Player =======================
std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move()
{
    const bgf::Board<char>* b = get_board_ptr();
    if (!b) return std::nullopt;

    const char me = get_symbol();
    const char opp = (me == 'X') ? 'O' : 'X';

    Grid g;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            g[r * 5 + c] = b->get_cell(r, c);

    int best_val = -1000000;
    std::vector<int> best_moves;

    for (int i : move_order())
    {
        if (g[i] != BL) continue;

        g[i] = me;
        const int v = wins(g, me) ? 10000 + depth
                                  : -negamax(g, opp, me, depth - 1, -100000, 100000);
        g[i] = BL;

        if (v > best_val) { best_val = v; best_moves = { i }; }
        else if (v == best_val) best_moves.push_back(i);
    }
    if (best_moves.empty()) return std::nullopt;

    std::uniform_int_distribution<int> d(0, (int)best_moves.size() - 1);
    const int idx = best_moves[d(rng)];
    return bgf::Move<char>(idx / 5, idx % 5, me);
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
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
            players[i] = std::make_shared<DiamondAIPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    while (true)
    {
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-4): ";
        int r, c;
        if (std::cin >> r >> c)
            return bgf::Move<char>(r, c, player.get_symbol());
        if (std::cin.eof()) std::exit(0);

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
    }
}
