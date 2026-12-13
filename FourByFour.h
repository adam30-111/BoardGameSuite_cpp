
#include "BoardGame_Framework.h"

using namespace bgf;
using namespace std;

class FourByFourBoard : public Board<char>
{
public:

    FourByFourBoard() : Board<char>(4, 4, '.')
    {
        board[0] = {'O', 'X', 'O', 'X'};
        board[3] = {'X', 'O', 'X', 'O'};
    }

    bool update_board(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;

    bool undo_move(const Move<char>& move) override;

    unique_ptr<Board<char>> clone() const override;

    vector<vector<char>> get_state() const
{
    return board;
}
};

class FourByFourConsoleUI : public ConsoleUI<char>
{
public:
    FourByFourConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

class FourByFourAIPlayer : public Player<char>
{
public:
    FourByFourAIPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};