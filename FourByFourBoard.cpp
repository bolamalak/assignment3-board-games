//
// Created by IT on 13/12/2026.
//

#include "FourByFourBoard.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

// ==================== FOUR BY FOUR BOARD ====================

// Create the 4x4 board and set the starting positions.
FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, ' ')
{
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::is_win( const bgf::Player<char>& player) const // Check whether the player has three marks in a line.
{
    char symbol = player.get_symbol();

    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            if (board[row][col] != symbol)
                continue;

            for (int d = 0; d < 4; ++d)
            {
                int r1 = row + dx[d];
                int c1 = col + dy[d];

                int r2 = row + 2 * dx[d];
                int c2 = col + 2 * dy[d];

                if (in_bounds(r2, c2) &&
                    board[r1][c1] == symbol &&
                    board[r2][c2] == symbol)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool FourByFourBoard::is_draw( const bgf::Player<char>& player) const // Check whether the next player has no moves or the move limit is reached.
{
    if (n_moves >= 100)
        return true;

    char opponent =
        player.get_symbol() == 'X' ? 'O' : 'X';

    return get_valid_moves(opponent).empty();
}

bool FourByFourBoard::update_board( const bgf::Move<char>& move) // Move one token to an adjacent empty position.
{
    if (!move.has_origin())
        return false;

    auto origin = move.get_origin();

    int from_row = origin->first;
    int from_col = origin->second;

    int to_row = move.get_x();
    int to_col = move.get_y();

    char symbol = move.get_symbol();

    if (!in_bounds(from_row, from_col) ||
        !in_bounds(to_row, to_col))
    {
        return false;
    }

    if (board[from_row][from_col] != symbol ||
        board[to_row][to_col] != ' ')
    {
        return false;
    }

    int row_difference = from_row - to_row;
    int col_difference = from_col - to_col;

    if (row_difference < 0)
        row_difference = -row_difference;

    if (col_difference < 0)
        col_difference = -col_difference;

    if (row_difference + col_difference != 1) // Movement is allowed only one square horizontally or vertically.
        return false;

    board[from_row][from_col] = ' ';
    board[to_row][to_col] = symbol;

    ++n_moves;
    return true;
}



bool FourByFourBoard::undo_move( const bgf::Move<char>& move) // Undo a previous move.
{
    if (!move.has_origin())
        return false;

    auto origin = move.get_origin();

    int from_row = origin->first;
    int from_col = origin->second;

    int to_row = move.get_x();
    int to_col = move.get_y();

    char symbol = move.get_symbol();

    if (!in_bounds(from_row, from_col) || !in_bounds(to_row, to_col))
    {
        return false;
    }

    if (board[to_row][to_col] != symbol || board[from_row][from_col] != ' ')
    {
        return false;
    }

    board[to_row][to_col] = ' ';
    board[from_row][from_col] = symbol;

    if (n_moves > 0)
        --n_moves;

    return true;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const // Return a copy of the board.
{
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const// Return all legal moves for a player.
{
    std::vector<bgf::Move<char>> moves;

    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            if (board[row][col] != symbol)
                continue;

            for (int d = 0; d < 4; ++d)
            {
                int new_row = row + dx[d];
                int new_col = col + dy[d];

                if (in_bounds(new_row, new_col) && board[new_row][new_col] == ' ')
                {
                    moves.emplace_back(
                        new_row, new_col, symbol, row, col);
                }
            }
        }
    }

    return moves;
}


// ==================== SMART AI PLAYER ====================

// Create the Smart AI player.
FourByFourSmartPlayer::FourByFourSmartPlayer( std::string name, char symbol)
    : bgf::Player<char>( name, symbol, bgf::PlayerType::AI)
{
}

char FourByFourSmartPlayer::opponent_symbol() const// Get the opponent's symbol.
{
    return get_symbol() == 'X' ? 'O' : 'X';
}

int FourByFourSmartPlayer::evaluate_board( const bgf::Board<char>& sim_board) const // Evaluate the board for the AI.
{
    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    int score = 0;

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            for (int d = 0; d < 4; ++d)
            {
                int r2 = row + 2 * dx[d];
                int c2 = col + 2 * dy[d];

                if (!sim_board.in_bounds(r2, c2))
                    continue;

                int my_count = 0;
                int opponent_count = 0;

                for (int step = 0; step < 3; ++step)
                {
                    char cell = sim_board.get_cell(
                        row + step * dx[d],
                        col + step * dy[d]);

                    if (cell == get_symbol())
                        ++my_count;

                    else if (cell == opponent_symbol())
                        ++opponent_count;
                }

                if (opponent_count == 0)
                {
                    if (my_count == 2)
                        score += 5;
                    else if (my_count == 1)
                        score += 1;
                }

                if (my_count == 0)
                {
                    if (opponent_count == 2)
                        score -= 5;
                    else if (opponent_count == 1)
                        score -= 1;
                }
            }
        }
    }

    return score;
}


// Minimax with limited search depth.
int FourByFourSmartPlayer::minimax( bgf::Board<char>& sim_board,int depth, bool is_maximizing) const
{
    bgf::Player<char> me(
        "AI", get_symbol(), bgf::PlayerType::AI);

    bgf::Player<char> opponent(
        "Opponent", opponent_symbol(), bgf::PlayerType::AI);

    if (sim_board.is_win(me))
        return 100 + depth;

    if (sim_board.is_win(opponent))
        return -100 - depth;

    if (sim_board.get_n_moves() >= 100)
        return 0;

    char current_symbol = is_maximizing ? get_symbol() : opponent_symbol();

    std::vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return 0;

    if (depth == 0)
        return evaluate_board(sim_board);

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
FourByFourSmartPlayer::choose_move()
{
    const bgf::Board<char>* original_board =
        get_board_ptr();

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
            int score = minimax(
                *simulation, 3, false);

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

    // Choose randomly between equally good moves.
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(
        0, static_cast<int>(best_moves.size()) - 1);

    return best_moves[dist(gen)];
}


// ==================== FOUR BY FOUR CONSOLE UI ====================

FourByFourConsoleUI::FourByFourConsoleUI()// Create the console interface.
    : bgf::ConsoleUI<char>(4)
{
}

// Set up the two players.
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players()
{
    auto create_player =
        [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);

        bgf::PlayerType type =
            prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourSmartPlayer>(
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
FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player)
{
    int from_row, from_col;
    int to_row, to_col;

    while (true)
    {
        std::cout << "\n" << player.get_name()
                  << " (" << player.get_symbol() << ")\n";

        std::cout << "Enter source row, column and destination row, column (0-3): ";

        if (!(std::cin >> from_row >> from_col >> to_row >> to_col))
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Invalid input. Please enter four numbers.\n";
            continue;
        }

        if (from_row < 0 || from_row > 3 ||
            from_col < 0 || from_col > 3 ||
            to_row < 0 || to_row > 3 ||
            to_col < 0 || to_col > 3)
        {
            std::cout << "Invalid position. Enter values from 0 to 3.\n";
            continue;
        }

        return bgf::Move<char>(
            to_row, to_col, player.get_symbol(),
            from_row, from_col);
    }
}
