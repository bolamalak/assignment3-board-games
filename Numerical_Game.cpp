#include "Infinity_Game.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

// Board constructor
InfinityBoard::InfinityBoard() : Board<char>(3, 3, ' ') {
}

// Update board
bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    // Remove oldest move
    if (moves.size() == 6) {
        int oldX = moves.front().first;
        int oldY = moves.front().second;

        board[oldX][oldY] = ' ';
        moves.pop();
    }

    // Add new move
    board[x][y] = symbol;
    moves.push({ x, y });

    n_moves = static_cast<int>(moves.size());

    return true;
}

// Check winner
bool InfinityBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s &&
            board[i][1] == s &&
            board[i][2] == s)
            return true;

        if (board[0][i] == s &&
            board[1][i] == s &&
            board[2][i] == s)
            return true;
    }

    // Check diagonals
    if (board[0][0] == s &&
        board[1][1] == s &&
        board[2][2] == s)
        return true;

    if (board[0][2] == s &&
        board[1][1] == s &&
        board[2][0] == s)
        return true;

    return false;
}

// Infinity game has no draw
bool InfinityBoard::is_draw(const Player<char>& player) const {
    return false;
}

// Get empty cells
vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> validMoves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                validMoves.push_back(Move<char>(i, j, symbol));
            }
        }
    }

    return validMoves;
}

// UI constructor
InfinityUI::InfinityUI() : ConsoleUI<char>(3) {
}

// Setup players
array<shared_ptr<Player<char>>, 2> InfinityUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string name;
        char symbol;
        int type;

        if (i == 0)
            symbol = 'X';
        else
            symbol = 'O';

        cout << "Enter player " << symbol << " name: ";
        getline(cin >> ws, name);

        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "Choose player type: ";

        while (!(cin >> type) || type < 1 || type > 2) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter 1 or 2: ";
        }

        if (type == 2) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }
        else {
            players[i] = make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN);
        }
    }

    return players;
}

// Get human move
optional<Move<char>> InfinityUI::get_human_move(
    const Player<char>& player) {

    int x, y;

    cout << player.get_name() << " enter x and y: ";

    while (!(cin >> x >> y) ||
        x < 0 || x > 2 ||
        y < 0 || y > 2) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter numbers from 0 to 2: ";
    }

    return Move<char>(x, y, player.get_symbol());
}