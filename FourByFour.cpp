
#include "FourByFour.h"
#include <cstdlib>

bool FourByFourBoard::update_board(const Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!move.has_origin())
        return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    if (!in_bounds(x, y) || !in_bounds(from_x, from_y))
        return false;

    char symbol = move.get_symbol();

    if (board[from_x][from_y] != symbol)
        return false;

    if (board[x][y] != '.')
        return false;

    int dx = abs(x - from_x);
    int dy = abs(y - from_y);

    if (dx + dy != 1)
        return false;

    board[from_x][from_y] = '.';
    board[x][y] = symbol;

    n_moves++;

    return true;
}

bool FourByFourBoard::is_win(const Player<char>& player) const
{
    char s = player.get_symbol();

    // Check rows
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            if (board[i][j] == s &&
                board[i][j + 1] == s &&
                board[i][j + 2] == s)
                return true;
        }
    }

    // Check columns
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 2; i++)
        {
            if (board[i][j] == s &&
                board[i + 1][j] == s &&
                board[i + 2][j] == s)
                return true;
        }
    }

    // Check diagonals
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            if (board[i][j] == s &&
                board[i + 1][j + 1] == s &&
                board[i + 2][j + 2] == s)
                return true;

            if (board[i][j + 2] == s &&
                board[i + 1][j + 1] == s &&
                board[i + 2][j] == s)
                return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const Player<char>& player) const
{
    char s = player.get_symbol();

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == s)
            {
                for (int k = 0; k < 4; k++)
                {
                    int x = i + dx[k];
                    int y = j + dy[k];

                    if (in_bounds(x, y) && board[x][y] == '.')
                        return false;
                }
            }
        }
    }

    return true;
}

vector<Move<char>> FourByFourBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == symbol)
            {
                for (int k = 0; k < 4; k++)
                {
                    int x = i + dx[k];
                    int y = j + dy[k];

                    if (in_bounds(x, y) && board[x][y] == '.')
                    {
                        moves.emplace_back(x, y, symbol, i, j);
                    }
                }
            }
        }
    }

    return moves;
}

bool FourByFourBoard::undo_move(const Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int x = move.get_x();
    int y = move.get_y();

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    if (!in_bounds(x, y) || !in_bounds(from_x, from_y))
        return false;

    char symbol = move.get_symbol();

    if (board[x][y] != symbol || board[from_x][from_y] != '.')
        return false;

    board[x][y] = '.';
    board[from_x][from_y] = symbol;

    if (n_moves > 0)
        n_moves--;

    return true;
}

unique_ptr<Board<char>> FourByFourBoard::clone() const
{
    return make_unique<FourByFourBoard>(*this);
}

FourByFourConsoleUI::FourByFourConsoleUI()
    : ConsoleUI<char>(4)
{
}

array<shared_ptr<Player<char>>, 2> FourByFourConsoleUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<Player<char>>
    {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM)
{
            return make_shared<RandomPlayer<char>>(name, symbol);
}

        if (type == PlayerType::AI)
{
            return make_shared<FourByFourAIPlayer>(name, symbol);
}

        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> FourByFourConsoleUI::get_human_move(
    const Player<char>& player)
{
    int from_x, from_y, to_x, to_y;

    cout << "\n" << player.get_name()
         << " (" << player.get_symbol() << ")\n";

    cout << "Enter piece position (row column): ";

    while (!(cin >> from_x >> from_y) ||
           from_x < 0 || from_x > 3 ||
           from_y < 0 || from_y > 3)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid position. Enter numbers from 0 to 3: ";
    }

    cout << "Enter destination (row column): ";

    while (!(cin >> to_x >> to_y) ||
           to_x < 0 || to_x > 3 ||
           to_y < 0 || to_y > 3)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid destination. Enter numbers from 0 to 3: ";
    }

    return Move<char>(
        to_x, to_y, player.get_symbol(), from_x, from_y
    );
}
FourByFourAIPlayer::FourByFourAIPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI)
{
}

int evaluate_board(const vector<vector<char>>& b, char ai)
{
    char opponent = (ai == 'X') ? 'O' : 'X';

    int score = 0;

    auto check_line = [&](char a, char c, char d)
    {
        int ai_count = (a == ai) + (c == ai) + (d == ai);
        int op_count = (a == opponent) + (c == opponent) + (d == opponent);

        if (ai_count == 3) score += 100;
        else if (ai_count == 2 && op_count == 0) score += 10;

        if (op_count == 3) score -= 100;
        else if (op_count == 2 && ai_count == 0) score -= 15;
    };

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            check_line(b[i][j], b[i][j+1], b[i][j+2]);
            check_line(b[j][i], b[j+1][i], b[j+2][i]);
        }
    }

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            check_line(b[i][j], b[i+1][j+1], b[i+2][j+2]);
            check_line(b[i][j+2], b[i+1][j+1], b[i+2][j]);
        }
    }

    return score;
}

optional<Move<char>> FourByFourAIPlayer::choose_move()
{
    auto board_ptr = dynamic_cast<const FourByFourBoard*>(get_board_ptr());

    if (!board_ptr)
        return nullopt;

    auto moves = board_ptr->get_valid_moves(get_symbol());

    if (moves.empty())
        return nullopt;

    int best_score = -100000;
    optional<Move<char>> best_move;

    for (const auto& move : moves)
    {
        auto copy = board_ptr->clone();

        if (!copy->update_board(move))
            continue;

        auto state = dynamic_cast<FourByFourBoard*>(copy.get());

        if (!state)
            continue;

        int score = evaluate_board(state->get_state(), get_symbol());

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
