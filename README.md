# Board Game Suite (C++)

Twelve two-player board games built on one object-oriented C++ framework, with a full-screen Win32 GUI.

**Course:** CS213 Object Oriented Programming, Assignment 3
Faculty of Computing and Artificial Intelligence, Cairo University

## Features

- 12 games in one main menu
- Three player types: Human, Random Computer and Smart AI (available in all games)
- Smart AI based on Minimax, Negamax, Alpha-Beta pruning or game-specific heuristics
- One templated framework shared by all games

## Games

| Game | Board | Rule | Smart AI |
|---|---|---|---|
| Classic XO | 3x3 | Three in a line wins | Minimax |
| Infinity Tic-Tac-Toe | 3x3 | Only the last six marks stay on the board; three in a line wins | Negamax + Alpha-Beta |
| Numerical Tic-Tac-Toe | 3x3 | Odd against even numbers; a full line summing to 15 wins | Negamax + Alpha-Beta |
| Obstacles Tic-Tac-Toe | 6x6 | Two obstacles appear after each round; four in a line wins | Heuristic |
| SUS | 3x3 | Players place S or U; most completed S-U-S lines wins | Heuristic |
| Four-in-a-row | 6x7 | Marks drop down a column; four in a line wins | Heuristic |
| 5x5 Tic-Tac-Toe | 5x5 | After 24 moves, most three-in-a-row lines wins | Minimax + Alpha-Beta |
| Word Tic-Tac-Toe | 3x3 | Place letters; completing a word from `dic.txt` wins | Heuristic |
| Misere Tic-Tac-Toe | 3x3 | Completing three in a line loses | Negamax + Alpha-Beta |
| Diamond Tic-Tac-Toe | 5x5 | A line of three and a line of four in different directions win | Negamax + Alpha-Beta |
| 4x4 Tic-Tac-Toe | 4x4 | Move your tokens to an adjacent cell; three in a line wins | Heuristic |
| Pyramid Tic-Tac-Toe | 1-3-5 | Three in a line wins | Minimax + Alpha-Beta |

## Getting Started

### Requirements

- Windows
- A C++17 compiler (MinGW-w64 g++ or Visual Studio)

### Build and run (MinGW)

From the folder that contains the source files:

```bash
g++ -std=c++17 *.cpp -o BoardGameSuite.exe -mwindows -static
./BoardGameSuite.exe
```

Keep `dic.txt` in the working directory, otherwise Word Tic-Tac-Toe will not start.

## How to Play

1. Choose a game from the menu.
2. Enter both player names and choose each player type.
3. Press **Play**.

Most games need a single click on a cell. The exceptions:

- **Numerical / Word:** pick a number or letter from the list, then click a cell.
- **Four-in-a-row:** click anywhere in a column.
- **4x4:** click your token, then the destination.

## Architecture

The framework (`BoardGame_Framework.h`, namespace `bgf`) separates four roles:

| Class | Responsibility |
|---|---|
| `Board<T>` | Game rules |
| `Player<T>` | Choosing moves |
| `UI<T>` | Input and display |
| `GameEngine<T>` | Turn control and game status |

Each game derives its own board class from `Board<T>`. The GUI in `main.cpp` reuses the same boards and AI players through `GameEngine<T>`, calling `submit_move()` for clicks and `step_ai()` for computer turns.

## Project Files

| File | Content |
|---|---|
| `BoardGame_Framework.h` | Core framework |
| `main.cpp` | Win32 GUI and main menu |
| `<Game>.h` / `<Game>.cpp` | One pair per game |
| `dic.txt` | Word list for Word Tic-Tac-Toe |

## Videos

- [Design, architecture and gameplay](https://drive.google.com/file/d/1Aumh0MUcK5_5sqWUQ8C5S_4UmT7Ns-tt/view?usp=drive_link)
- [Graphical user interface](https://drive.google.com/file/d/1NaZGLF5etfztk_yaM_X2HV-wEfLkaaNK/view?usp=drive_link)

## Team

| Member | Contribution |
|---|---|
| Salma Wail Deebah | SUS, Four-in-a-row, Numerical, Obstacles |
| Adam Sameh Said | 5x5, Word, Infinity, GUI and main program |
| Youssef Tamer Abdelsalam | Misere, Diamond, Infinity |
| Fares Yasser Mahmoud | 4x4, Pyramid, main program, report and video |
