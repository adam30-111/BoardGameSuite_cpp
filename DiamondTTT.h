#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <vector>
#include <string>
#include <iostream>
#include <optional>
#include <memory>
#include <random>
#include <cstdlib>


inline bool diamond_valid(int r, int c)
{
    return r >= 0 && r < 5 && c >= 0 && c < 5;
}

class DiamondBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int total_cells = 0;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondAIPlayer : public bgf::Player<char>
{
    int depth;
    std::mt19937 rng{ std::random_device{}() };
public:
    DiamondAIPlayer(std::string name, char symbol, int depth = 4)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), depth(depth) {}

    std::optional<bgf::Move<char>> choose_move() override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char>
{
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
