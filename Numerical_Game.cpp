//
// Created by IT on 05/12/2026.
//
#include "Numerical_Game.h"
#include <iostream>
#include <limits>

// Constructor: create a 3x3 board
NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, 0) {
}

// Check if any row, column, or diagonal sums to 15
bool NumericalBoard::has_15_line() const {

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != 0 &&
            board[1][j] != 0 &&
            board[2][j] != 0 &&
            board[0][j] + board[1][j] + board[2][j] == 15) {
            return true;
        }
    }

    // Check first diagonal
    if (board[0][0] != 0 &&
        board[1][1] != 0 &&
        board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    // Check second diagonal
    if (board[0][2] != 0 &&
        board[1][1] != 0 &&
        board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }

    return false;
}

// Update the board after checking the move
bool NumericalBoard::update_board(const bgf::Move<int>& move) {

    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();

    // Check board boundaries
    if (!in_bounds(row, col)) return false;

    // Check if the cell is empty
    if (board[row][col] != 0) return false;

    // Check if the number is between 1 and 9
    if (number < 1 || number > 9) return false;

    // Player 1 uses odd numbers
    if (n_moves % 2 == 0 && number % 2 == 0) return false;

    // Player 2 uses even numbers
    if (n_moves % 2 == 1 && number % 2 != 0) return false;

    // Check that the number has not been used before
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == number) return false;
        }
    }

    // Place the number
    board[row][col] = number;
    n_moves++;

    return true;
}

// Undo the last move
bool NumericalBoard::undo_move(const bgf::Move<int>& move) {

    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col)) return false;
    if (board[row][col] == 0) return false;

    board[row][col] = 0;
    n_moves--;

    return true;
}

// Check if a winning line exists
bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    return has_15_line();
}

// Check for a draw
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !has_15_line();
}

// Create a copy of the board
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {

    auto copy = std::make_unique<NumericalBoard>();

    copy->board = board;
    copy->n_moves = n_moves;

    return copy;
}

// Get all valid moves for a player
std::vector<bgf::Move<int>>
NumericalBoard::get_valid_moves(int symbol) const {

    std::vector<bgf::Move<int>> moves;

    if (symbol != 1 && symbol != 2) return moves;

    for (int number = 1; number <= 9; number++) {

        // Player 1 gets odd numbers, Player 2 gets even numbers
        if (number % 2 != symbol % 2) continue;

        bool used = false;

        // Check if the number was already used
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == number) {
                    used = true;
                }
            }
        }

        // Add every empty cell as a possible move
        if (!used) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (board[i][j] == 0) {
                        moves.emplace_back(i, j, number);
                    }
                }
            }
        }
    }

    return moves;
}

// UI constructor
NumericalUI::NumericalUI()
    : bgf::ConsoleUI<int>(3) {
}

// Create the two players
std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;

    for (int i = 0; i < 2; i++) {

        std::string player_name;
        int choice;

        std::cout << "\nEnter Player " << i + 1 << " name: ";
        std::getline(std::cin >> std::ws, player_name);

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "Your choice: ";

        while (!(std::cin >> choice) ||
               (choice != 1 && choice != 2)) {

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Please enter 1 or 2: ";
        }

        int symbol = (i == 0) ? 1 : 2;

        if (choice == 2) {
            players[i] =
                std::make_shared<bgf::RandomPlayer<int>>(
                    player_name, symbol
                );
        }
        else {
            players[i] =
                std::make_shared<bgf::Player<int>>(
                    player_name,
                    symbol,
                    bgf::PlayerType::HUMAN
                );
        }
    }

    return players;
}

// Read a human player's move
std::optional<bgf::Move<int>>
NumericalUI::get_human_move(const bgf::Player<int>& player) {

    int number, row, col;

    std::cout << "\n" << player.get_name() << " (";

    if (player.get_symbol() == 1)
        std::cout << "Odd numbers";
    else
        std::cout << "Even numbers";

    std::cout << "), enter number, row and column (0-2): ";

    if (!(std::cin >> number >> row >> col)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    // Use the same coordinates displayed on the board (0, 1, 2)
    return bgf::Move<int>(row, col, number);
}
