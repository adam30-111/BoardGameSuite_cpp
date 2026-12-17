#include "SUS_Game.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <random>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, '.') {}

int SUSBoard::count_all_sus() const {
    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') count++;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') count++;
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') count++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') count++;
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(move.get_symbol()));

    if (!in_bounds(x, y) || board[x][y] != '.' || (sym != 'S' && sym != 'U')) {
        return false;
    }

    board[x][y] = sym;
    n_moves++;

    int current_sus = count_all_sus();
    int gained = current_sus - last_sus_count;
    if (gained > 0) {
        if (sym == 'S') score_S += gained;
        else score_U += gained;
        last_sus_count = current_sus;
        std::cout << ">> SUS formed! Scores -> S: " << score_S << " | U: " << score_U << "\n";
    }
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char sym = static_cast<char>(std::toupper(player.get_symbol()));
    if (sym == 'S') return score_S > score_U;
    if (sym == 'U') return score_U > score_S;
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && score_S == score_U);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == '.') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

int SUSBoard::simulate_gain(int r, int c, char sym) const {
    int before = count_all_sus();
    SUSBoard copy = *this;
    copy.board[r][c] = static_cast<char>(std::toupper(sym));
    return copy.count_all_sus() - before;
}

bool SUSBoard::gives_opponent_sus(int r, int c, char my_sym) const {
    char opp_sym = (std::toupper(my_sym) == 'S') ? 'U' : 'S';
    SUSBoard copy = *this;
    copy.board[r][c] = static_cast<char>(std::toupper(my_sym));

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (copy.board[i][j] == '.' && copy.simulate_gain(i, j, opp_sym) > 0) {
                return true;
            }
        }
    }
    return false;
}

SUSAIPlayer::SUSAIPlayer(const std::string& name, char symbol, std::shared_ptr<SUSBoard> b)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), board_ptr(std::move(b)) {}

std::optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
    char sym = get_symbol();
    auto moves = board_ptr->get_valid_moves(sym);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_gain = 0;
    std::optional<bgf::Move<char>> best_move;
    for (const auto& m : moves) {
        int gain = board_ptr->simulate_gain(m.get_x(), m.get_y(), sym);
        if (gain > best_gain) {
            best_gain = gain;
            best_move = m;
        }
    }
    if (best_move.has_value()) {
        std::cout << get_name() << " (AI) plays (" << best_move->get_x() << ", " << best_move->get_y() << ")\n";
        return best_move;
    }

    std::vector<bgf::Move<char>> safe_moves;
    for (const auto& m : moves) {
        if (!board_ptr->gives_opponent_sus(m.get_x(), m.get_y(), sym)) {
            safe_moves.push_back(m);
        }
    }

    std::mt19937 rng{ std::random_device{}() };
    const auto& pool = safe_moves.empty() ? moves : safe_moves;
    std::uniform_int_distribution<size_t> dist(0, pool.size() - 1);
    auto chosen = pool[dist(rng)];

    std::cout << get_name() << " (AI) plays (" << chosen.get_x() << ", " << chosen.get_y() << ")\n";
    return chosen;
}

SUSConsoleUI::SUSConsoleUI(std::shared_ptr<SUSBoard> b)
    : bgf::ConsoleUI<char>(3), board_ptr(std::move(b)) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (S)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (U)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_player = [&](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<SUSAIPlayer>(name, sym, board_ptr);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
        };

    return { make_player(name1, 'S', type1), make_player(name2, 'U', type2) };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ")'s turn. Enter row (0-2) and col (0-2): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}