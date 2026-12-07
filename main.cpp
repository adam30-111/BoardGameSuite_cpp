#include <iostream>
#include <limits>
#include <memory>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "InfinityTTT.h"
#include "NumericalTTT.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumConsoleUI>();
    auto board = std::make_shared<NumBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

int main() {
    bool running = true;

    while (running) {
        std::cout << "\n===== GAMES MENU =====\n"
                  << "1. X-O Game\n"
                  << "2. Infinity Tic-Tac-Toe\n"
                  << "3. Numerical Tic-Tac-Toe\n"
                  << "0. Exit\n> ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_infinity();
            break;
        case 3:
            play_numerical();
            break;
        case 0:
            std::cout << "Goodbye!\n";
            running = false;
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}