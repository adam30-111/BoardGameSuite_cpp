#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>

class FourInARowBoard : public bgf::Board<char> {
public:
    FourInARowBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool simulate_win(int col, char sym) const;
    int evaluate_col(int col, char sym) const;
};

class FourInARowAIPlayer : public bgf::Player<char> {
private:
    std::shared_ptr<FourInARowBoard> board_ptr;

public:
    FourInARowAIPlayer(const std::string& name, char symbol, std::shared_ptr<FourInARowBoard> b);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourInARowUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<FourInARowBoard> board_ptr;

public:
    explicit FourInARowUI(std::shared_ptr<FourInARowBoard> b);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};