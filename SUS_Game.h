#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>

class SUSBoard : public bgf::Board<char> {
private:
    int score_S = 0;
    int score_U = 0;
    int last_sus_count = 0;
    int count_all_sus() const;

public:
    SUSBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int simulate_gain(int r, int c, char sym) const;
    bool gives_opponent_sus(int r, int c, char my_sym) const;
};

class SUSAIPlayer : public bgf::Player<char> {
private:
    std::shared_ptr<SUSBoard> board_ptr;

public:
    SUSAIPlayer(const std::string& name, char symbol, std::shared_ptr<SUSBoard> b);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<SUSBoard> board_ptr;

public:
    explicit SUSConsoleUI(std::shared_ptr<SUSBoard> b);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};