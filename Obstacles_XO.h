#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <random>

class ObstaclesBoard : public bgf::Board<char> {
private:
    std::mt19937 rng{ std::random_device{}() };
    void add_random_obstacles(int count);

public:
    ObstaclesBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool simulate_win(int r, int c, char sym) const;
};

class ObstaclesAIPlayer : public bgf::Player<char> {
private:
    std::shared_ptr<ObstaclesBoard> board_ptr;

public:
    ObstaclesAIPlayer(const std::string& name, char symbol, std::shared_ptr<ObstaclesBoard> b);
    std::optional<bgf::Move<char>> choose_move() override;
};

class ObstaclesUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<ObstaclesBoard> board_ptr;

public:
    explicit ObstaclesUI(std::shared_ptr<ObstaclesBoard> b);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};