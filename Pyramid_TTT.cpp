#include "Pyramid_TTT.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK)
{
}

bool PyramidBoard::update_board(const bgf::Move<char>& move)
{
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c))
        return false;

    if ((r == 0 && c != 2) ||
        (r == 1 && (c < 1 || c > 3)))
        return false;

    if (board[r][c] != BLANK)
        return false;

    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move)
{
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c))
        return false;

    if ((r == 0 && c != 2) ||
        (r == 1 && (c < 1 || c > 3)) ||
        board[r][c] == BLANK)
        return false;

    board[r][c] = BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const
{
    const char s = player.get_symbol();

    const int lines[7][3][2] = {
        {{2,0},{2,1},{2,2}},
        {{2,1},{2,2},{2,3}},
        {{2,2},{2,3},{2,4}},
        {{1,1},{1,2},{1,3}},
        {{0,2},{1,2},{2,2}},
        {{0,2},{1,1},{2,0}},
        {{0,2},{1,3},{2,4}}
    };

    for (int i = 0; i < 7; ++i)
    {
        bool complete = true;
        for (int j = 0; j < 3; ++j)
        {
            int r = lines[i][j][0];
            int c = lines[i][j][1];
            if (board[r][c] != s)
                complete = false;
        }
        if (complete)
            return true;
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
{
    return make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; ++r)
    {
        for (int c = 0; c < 5; ++c)
        {
            bool pyramid_cell =
                (r == 0 && c == 2) ||
                (r == 1 && c >= 1 && c <= 3) ||
                (r == 2);

            if (pyramid_cell && board[r][c] == BLANK)
                moves.emplace_back(r, c, symbol);
        }
    }

    return moves;
}

static int minimax(
    bgf::Board<char>& board,
    const bgf::Player<char>& ai_player,
    const bgf::Player<char>& opponent,
    char turn,
    int depth,
    int alpha,
    int beta)
{
    if (board.is_win(ai_player))
        return 10 - depth;

    if (board.is_win(opponent))
        return depth - 10;

    if (board.is_draw(ai_player))
        return 0;

    const bool maximizing = (turn == ai_player.get_symbol());
    const auto moves = board.get_valid_moves(turn);

    if (maximizing)
    {
        int best = numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            board.update_board(move);
            int score = minimax(board, ai_player, opponent,
                opponent.get_symbol(), depth + 1, alpha, beta);
            board.undo_move(move);

            best = max(best, score);
            alpha = max(alpha, best);
            if (beta <= alpha)
                break;
        }

        return best;
    }
    else
    {
        int best = numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            board.update_board(move);
            int score = minimax(board, ai_player, opponent,
                ai_player.get_symbol(), depth + 1, alpha, beta);
            board.undo_move(move);

            best = min(best, score);
            beta = min(beta, best);
            if (beta <= alpha)
                break;
        }

        return best;
    }
}

PyramidMinimaxPlayer::PyramidMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move()
{
    const bgf::Board<char>* original = get_board_ptr();
    if (!original)
        return nullopt;

    unique_ptr<bgf::Board<char>> simulation = original->clone();
    if (!simulation)
        return nullopt;

    const char ai_symbol = get_symbol();
    const char opponent_symbol = (ai_symbol == 'X') ? 'O' : 'X';

    bgf::Player<char> ai_probe("AI", ai_symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    const auto moves = simulation->get_valid_moves(ai_symbol);
    if (moves.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves)
    {
        simulation->update_board(move);
        int score = minimax(*simulation, ai_probe, opponent_probe,
            opponent_symbol, 1,
            numeric_limits<int>::min(), numeric_limits<int>::max());
        simulation->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<PyramidMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(
    const bgf::Player<char>& player)
{
    int r, c;

    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column.\n";
    cout << "Top: (0,2), middle: columns 1-3, bottom: columns 0-4.\n> ";

    while (!(cin >> r >> c) ||
        r < 0 || r > 2 || c < 0 || c > 4 ||
        (r == 0 && c != 2) ||
        (r == 1 && (c < 1 || c > 3)))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid position. Enter a valid row and column: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}

void PyramidConsoleUI::display_board_matrix(
    const vector<vector<char>>& matrix) const
{
    cout << "\n       " << matrix[0][2] << "       (0,2)\n";
    cout << "    (1,1) " << matrix[1][1]
         << "   (1,2) " << matrix[1][2]
         << "   (1,3) " << matrix[1][3] << "\n";
    cout << "(2,0) " << matrix[2][0]
         << "  (2,1) " << matrix[2][1]
         << "  (2,2) " << matrix[2][2]
         << "  (2,3) " << matrix[2][3]
         << "  (2,4) " << matrix[2][4] << "\n\n";
}
