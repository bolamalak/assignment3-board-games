//
// Created by IT on 14/12/2026.
//

#include "PyramidBoard.h"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <limits>
#include <random>

// ==================== PYRAMID BOARD ====================

// Create a board with 3 rows and 5 columns.
PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, ' ')
{
}

bool PyramidBoard::is_valid_position(int row, int col) const // Check whether a position belongs to the pyramid.
{
    if (row < 0 || row >= 3 || col < 0 || col >= 5)
    {
        return false;
    }

    if (row == 0)
        return col == 2;

    if (row == 1)
        return col >= 1 && col <= 3;

    return true;
}

// Check all winning lines.
bool PyramidBoard::has_three_in_line(char symbol) const
{
    const int lines[7][3][2] =
    {
        {{1, 1}, {1, 2}, {1, 3}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{2, 1}, {2, 2}, {2, 3}},
        {{2, 2}, {2, 3}, {2, 4}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}},
        {{0, 2}, {1, 3}, {2, 4}}
    };

    for (int i = 0; i < 7; ++i)
    {
        bool match = true;

        for (int j = 0; j < 3; ++j)
        {
            int row = lines[i][j][0];
            int col = lines[i][j][1];

            if (board[row][col] != symbol)
            {
                match = false;
                break;
            }
        }

        if (match)
            return true;
    }

    return false;
}

// Place X or O in an empty position.
bool PyramidBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_position(row, col))
        return false;

    if (board[row][col] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    ++n_moves;

    return true;
}

// Undo a previous move.
bool PyramidBoard::undo_move(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();

    if (!is_valid_position(row, col))
        return false;

    if (board[row][col] != move.get_symbol())
        return false;

    board[row][col] = BLANK;

    if (n_moves > 0)
        --n_moves;

    return true;
}

// Check whether the player has won.
bool PyramidBoard::is_win(const bgf::Player<char>& player) const
{
    return has_three_in_line(player.get_symbol());
}

// Check whether all nine positions are occupied.
bool PyramidBoard::is_draw(const bgf::Player<char>&) const
{
    return n_moves == 9;
}

// Create a copy of the board.
std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
{
    return std::make_unique<PyramidBoard>(*this);
}

// Return all empty positions.
std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 5; ++col)
        {
            if (is_valid_position(row, col) &&
                board[row][col] == BLANK)
            {
                moves.emplace_back(row, col, symbol);
            }
        }
    }

    return moves;
}

// Return the board matrix with # in invalid positions.
std::vector<std::vector<char>>
PyramidBoard::get_display_matrix() const
{
    std::vector<std::vector<char>> display = board;

    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 5; ++col)
        {
            if (!is_valid_position(row, col))
            {
                display[row][col] = '#';
            }
        }
    }

    return display;
}

// ==================== PYRAMID SMART AI ====================

// Create the Smart AI player.
PyramidSmartPlayer::PyramidSmartPlayer(
    std::string name, char symbol)
    : bgf::Player<char>(
        name, symbol, bgf::PlayerType::AI)
{
}

// Get the opponent's symbol.
char PyramidSmartPlayer::opponent_symbol() const
{
    return get_symbol() == 'X' ? 'O' : 'X';
}

// Evaluate the current board.
int PyramidSmartPlayer::evaluate_board(
    const bgf::Board<char>& sim_board) const
{
    const int lines[7][3][2] =
    {
        {{1, 1}, {1, 2}, {1, 3}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{2, 1}, {2, 2}, {2, 3}},
        {{2, 2}, {2, 3}, {2, 4}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}},
        {{0, 2}, {1, 3}, {2, 4}}
    };

    int score = 0;

    for (int i = 0; i < 7; ++i)
    {
        int my_count = 0;
        int opponent_count = 0;

        for (int j = 0; j < 3; ++j)
        {
            int row = lines[i][j][0];
            int col = lines[i][j][1];

            char cell = sim_board.get_cell(row, col);

            if (cell == get_symbol())
                ++my_count;
            else if (cell == opponent_symbol())
                ++opponent_count;
        }

        if (opponent_count == 0)
        {
            if (my_count == 1)
                score += 2;
            else if (my_count == 2)
                score += 8;
        }

        if (my_count == 0)
        {
            if (opponent_count == 1)
                score -= 2;
            else if (opponent_count == 2)
                score -= 8;
        }
    }

    return score;
}

// Minimax with limited search depth.
int PyramidSmartPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const
{
    bgf::Player<char> me(
        "AI", get_symbol(), bgf::PlayerType::AI);

    bgf::Player<char> opponent(
        "Opponent", opponent_symbol(), bgf::PlayerType::AI);

    if (sim_board.is_win(me))
        return 100 + depth;

    if (sim_board.is_win(opponent))
        return -100 - depth;

    if (sim_board.is_draw(me))
        return 0;

    if (depth == 0)
        return evaluate_board(sim_board);

    char current_symbol =
        is_maximizing ? get_symbol() : opponent_symbol();

    std::vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            if (sim_board.update_board(move))
            {
                int score = minimax(
                    sim_board, depth - 1, false);

                sim_board.undo_move(move);

                best_score = std::max(best_score, score);
            }
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            if (sim_board.update_board(move))
            {
                int score = minimax(
                    sim_board, depth - 1, true);

                sim_board.undo_move(move);

                best_score = std::min(best_score, score);
            }
        }

        return best_score;
    }
}

// Choose the best available move.
std::optional<bgf::Move<char>>
PyramidSmartPlayer::choose_move()
{
    const bgf::Board<char>* original_board = get_board_ptr();

    if (original_board == nullptr)
        return std::nullopt;

    auto simulation = original_board->clone();

    if (!simulation)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves =
        simulation->get_valid_moves(get_symbol());

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : moves)
    {
        if (simulation->update_board(move))
        {
            int score = minimax(*simulation, 4, false);

            simulation->undo_move(move);

            if (score > best_score)
            {
                best_score = score;
                best_moves.clear();
                best_moves.push_back(move);
            }
            else if (score == best_score)
            {
                best_moves.push_back(move);
            }
        }
    }

    if (best_moves.empty())
        return std::nullopt;

    // Choose randomly among equally good moves.
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(
        0, static_cast<int>(best_moves.size()) - 1);

    return best_moves[dist(gen)];
}

// ==================== PYRAMID CONSOLE UI ====================

// Create the console interface.
PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(4)
{
}

// Set up the two players.
std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players()
{
    auto create_player =
        [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<PyramidSmartPlayer>(
                name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

// Get a move from a human player.
std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(
    const bgf::Player<char>& player)
{
    int row, col;

    while (true)
    {
        std::cout << "\n" << player.get_name()
                  << " (" << player.get_symbol() << ")";

        std::cout << "\nEnter row and column (starting from 0): ";

        if (!(std::cin >> row >> col))
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        bool valid_position =
            (row == 0 && col == 2) ||
            (row == 1 && col >= 1 && col <= 3) ||
            (row == 2 && col >= 0 && col <= 4);

        if (!valid_position)
        {
            std::cout << "Invalid pyramid position. Try again.\n";
            continue;
        }

        const bgf::Board<char>* current_board =
            player.get_board_ptr();

        if (current_board == nullptr)
            return std::nullopt;

        if (current_board->get_cell(row, col) != ' ')
        {
            std::cout << "This position is already occupied. Try again.\n";
            continue;
        }

        return bgf::Move<char>(
            row, col, player.get_symbol());
    }
}
