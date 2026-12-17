#include "Obstacles_XO.h"
#include <iostream>
#include <limits>
#include <cctype>

ObstaclesBoard::ObstaclesBoard() : bgf::Board<char>(6, 6, '.') {}

void ObstaclesBoard::add_random_obstacles(int count) {
    std::vector<std::pair<int, int>> empties;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == '.') {
                empties.emplace_back(r, c);
            }
        }
    }
    for (int i = 0; i < count && !empties.empty(); ++i) {
        std::uniform_int_distribution<size_t> dist(0, empties.size() - 1);
        size_t idx = dist(rng);
        board[empties[idx].first][empties[idx].second] = '#';
        empties.erase(empties.begin() + idx);
        n_moves++;
    }
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(move.get_symbol()));

    if (!in_bounds(x, y) || board[x][y] != '.') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;

    if (n_moves % 2 == 0) {
        add_random_obstacles(2);
        std::cout << ">> 2 new obstacles (#) added to the board!\n";
    }
    return true;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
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

bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves >= rows * columns && !is_win(player));
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == '.') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

bool ObstaclesBoard::simulate_win(int r, int c, char sym) const {
    if (!in_bounds(r, c) || board[r][c] != '.') return false;
    ObstaclesBoard copy = *this;
    copy.board[r][c] = static_cast<char>(std::toupper(sym));
    bgf::Player<char> temp("temp", sym, bgf::PlayerType::HUMAN);
    return copy.is_win(temp);
}

ObstaclesAIPlayer::ObstaclesAIPlayer(const std::string& name, char symbol, std::shared_ptr<ObstaclesBoard> b)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), board_ptr(std::move(b)) {}

std::optional<bgf::Move<char>> ObstaclesAIPlayer::choose_move() {
    char sym = get_symbol();
    char opp = (std::toupper(sym) == 'X') ? 'O' : 'X';
    auto moves = board_ptr->get_valid_moves(sym);
    if (moves.empty()) return std::nullopt;

    for (const auto& m : moves) {
        if (board_ptr->simulate_win(m.get_x(), m.get_y(), sym)) {
            std::cout << get_name() << " (AI) plays (" << m.get_x() << ", " << m.get_y() << ")\n";
            return m;
        }
    }

    for (const auto& m : moves) {
        if (board_ptr->simulate_win(m.get_x(), m.get_y(), opp)) {
            std::cout << get_name() << " (AI) plays (" << m.get_x() << ", " << m.get_y() << ")\n";
            return m;
        }
    }

    std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<size_t> dist(0, moves.size() - 1);
    auto chosen = moves[dist(rng)];

    std::cout << get_name() << " (AI) plays (" << chosen.get_x() << ", " << chosen.get_y() << ")\n";
    return chosen;
}

ObstaclesUI::ObstaclesUI(std::shared_ptr<ObstaclesBoard> b)
    : bgf::ConsoleUI<char>(3), board_ptr(std::move(b)) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_player = [&](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<ObstaclesAIPlayer>(name, sym, board_ptr);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
        };

    return { make_player(name1, 'X', type1), make_player(name2, 'O', type2) };
}

std::optional<bgf::Move<char>> ObstaclesUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ")'s turn. Enter row (0-5) and col (0-5): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}