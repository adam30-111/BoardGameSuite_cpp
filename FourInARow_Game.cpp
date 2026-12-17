#include "FourInARow_Game.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <random>
#include <cmath>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, '.') {}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = static_cast<char>(std::toupper(move.get_symbol()));

    if (col < 0 || col >= columns) return false;

    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == '.') {
            board[r][col] = sym;
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char s = static_cast<char>(std::toupper(player.get_symbol()));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != s) continue;
            if (c + 3 < columns && board[r][c + 1] == s && board[r][c + 2] == s && board[r][c + 3] == s) return true;
            if (r + 3 < rows && board[r + 1][c] == s && board[r + 2][c] == s && board[r + 3][c] == s) return true;
            if (r + 3 < rows && c + 3 < columns && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) return true;
            if (r - 3 >= 0 && c + 3 < columns && board[r - 1][c + 1] == s && board[r - 2][c + 2] == s && board[r - 3][c + 3] == s) return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == rows * columns && !is_win(player));
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        if (board[0][c] == '.') {
            moves.emplace_back(0, c, symbol);
        }
    }
    return moves;
}

bool FourInARowBoard::simulate_win(int col, char sym) const {
    FourInARowBoard copy = *this;
    if (!copy.update_board(bgf::Move<char>(0, col, sym))) return false;
    bgf::Player<char> temp("temp", sym, bgf::PlayerType::HUMAN);
    return copy.is_win(temp);
}

int FourInARowBoard::evaluate_col(int col, char sym) const {
    FourInARowBoard copy = *this;
    if (!copy.update_board(bgf::Move<char>(0, col, sym))) return -1000;
    char s = static_cast<char>(std::toupper(sym));
    char opp = (s == 'X') ? 'O' : 'X';
    if (copy.simulate_win(col, opp)) return -500;
    return 10 - std::abs(3 - col);
}

FourInARowAIPlayer::FourInARowAIPlayer(const std::string& name, char symbol, std::shared_ptr<FourInARowBoard> b)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), board_ptr(std::move(b)) {}

std::optional<bgf::Move<char>> FourInARowAIPlayer::choose_move() {
    char sym = get_symbol();
    char opp = (std::toupper(sym) == 'X') ? 'O' : 'X';
    auto moves = board_ptr->get_valid_moves(sym);
    if (moves.empty()) return std::nullopt;

    for (const auto& m : moves) {
        if (board_ptr->simulate_win(m.get_y(), sym)) {
            std::cout << get_name() << " (AI) plays column " << m.get_y() << "\n";
            return m;
        }
    }

    for (const auto& m : moves) {
        if (board_ptr->simulate_win(m.get_y(), opp)) {
            std::cout << get_name() << " (AI) plays column " << m.get_y() << "\n";
            return m;
        }
    }

    int best_score = -10000;
    std::vector<bgf::Move<char>> best_moves;
    for (const auto& m : moves) {
        int score = board_ptr->evaluate_col(m.get_y(), sym);
        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(m);
        }
        else if (score == best_score) {
            best_moves.push_back(m);
        }
    }

    std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<size_t> dist(0, best_moves.size() - 1);
    auto chosen = best_moves[dist(rng)];

    std::cout << get_name() << " (AI) plays column " << chosen.get_y() << "\n";
    return chosen;
}

FourInARowUI::FourInARowUI(std::shared_ptr<FourInARowBoard> b)
    : bgf::ConsoleUI<char>(3), board_ptr(std::move(b)) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_player = [&](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<FourInARowAIPlayer>(name, sym, board_ptr);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
        };

    return { make_player(name1, 'X', type1), make_player(name2, 'O', type2) };
}

std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << player.get_name() << " (" << player.get_symbol() << ")'s turn. Enter column (0-6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}