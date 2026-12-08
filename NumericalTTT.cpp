#include "NumericalTTT.h"

bool NumBoard::is_valid_number_for_player(int num) const {
    if (num < 1 || num > 9 || used_numbers.count(num)) return false;
    bool is_odd_turn = (n_moves % 2 == 0);
    return is_odd_turn ? (num % 2 != 0) : (num % 2 == 0);
}

NumBoard::NumBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0 || !is_valid_number_for_player(num)) {
        return false;
    }

    board[x][y] = num;
    used_numbers.insert(num);
    n_moves++;
    return true;
}

bool NumBoard::is_win(const bgf::Player<int>& player) const {
    auto check_line = [](int a, int b, int c) {
        return (a != 0 && b != 0 && c != 0) && (a + b + c == 15);
        };

    for (int i = 0; i < 3; ++i) {
        if (check_line(board[i][0], board[i][1], board[i][2])) return true;
        if (check_line(board[0][i], board[1][i], board[2][i])) return true;
    }
    if (check_line(board[0][0], board[1][1], board[2][2])) return true;
    if (check_line(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool NumBoard::is_draw(const bgf::Player<int>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::vector<bgf::Move<int>> NumBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    int start = (n_moves % 2 == 0) ? 1 : 2;
    for (int num = start; num <= 9; num += 2) {
        if (!used_numbers.count(num)) {
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    if (board[i][j] == 0) {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }
    return moves;
}

NumConsoleUI::NumConsoleUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (Odd numbers: 1, 3, 5, 7, 9)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (Even numbers: 2, 4, 6, 8)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    std::shared_ptr<bgf::Player<int>> p1;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }
    else {
        p1 = std::make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    }

    std::shared_ptr<bgf::Player<int>> p2;
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<bgf::RandomPlayer<int>>(name2, 2);
    }
    else {
        p2 = std::make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
    }

    return { p1, p2 };
}

std::optional<bgf::Move<int>> NumConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    std::string parity = (player.get_symbol() == 1) ? "odd (1, 3, 5, 7, 9)" : "even (2, 4, 6, 8)";
    std::cout << player.get_name() << "'s turn. Enter row (0-2), column (0-2), and an unused " << parity << " number: ";

    if (!(std::cin >> x >> y >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<int>(x, y, num);
}
