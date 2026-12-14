#include "Memory_Game.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

MemoryBoard::MemoryBoard()
    : Board<char>(3, 3, ' ') {
}

bool MemoryBoard::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != ' ') {
        return false;
    }

    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool MemoryBoard::is_win(
    const Player<char>& player) const {

    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {

        if (board[i][0] == s &&
            board[i][1] == s &&
            board[i][2] == s) {
            return true;
        }

        if (board[0][i] == s &&
            board[1][i] == s &&
            board[2][i] == s) {
            return true;
        }
    }

    if (board[0][0] == s &&
        board[1][1] == s &&
        board[2][2] == s) {
        return true;
    }

    if (board[0][2] == s &&
        board[1][1] == s &&
        board[2][0] == s) {
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(
    const Player<char>& player) const {

    return n_moves == 9 && !is_win(player);
}

vector<Move<char>> MemoryBoard::get_valid_moves(
    char symbol) const {

    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// Hena bn5fy el X wel O mn el shasha

vector<vector<char>> MemoryBoard::get_display_matrix() const {

    vector<vector<char>> hiddenBoard = board;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            hiddenBoard[i][j] = ' ';
        }
    }

    return hiddenBoard;
}

MemoryUI::MemoryUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2>
MemoryUI::setup_players() {

    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        char symbol;

        if (i == 0) {
            symbol = 'X';
        }
        else {
            symbol = 'O';
        }

        string name;
        int choice;

        cout << "Enter player " << i + 1 << " name: ";
        getline(cin >> ws, name);

        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "3. Smart AI\n";
        cout << "Choose player type: ";

        while (!(cin >> choice) ||
            choice < 1 || choice > 3) {

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            cout << "Enter 1, 2 or 3: ";
        }

        if (choice == 2) {

            players[i] =
                make_shared<RandomPlayer<char>>(name, symbol);
        }

        // Hena ekhtyar el Smart AI

        else if (choice == 3) {

            players[i] =
                make_shared<MemorySmartAI>(name, symbol);
        }

        else {

            players[i] = make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN);
        }
    }

    return players;
}

optional<Move<char>> MemoryUI::get_human_move(
    const Player<char>& player) {

    int x, y;

    cout << player.get_name() << " ("
        << player.get_symbol() << ")\n";

    cout << "Enter row and column (0 to 2): ";

    while (!(cin >> x >> y) ||
        x < 0 || x > 2 || y < 0 || y > 2) {

        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Try again: ";
    }

    return Move<char>(x, y, player.get_symbol());
}


// Hena el goz2 bta3 el Smart AI

MemorySmartAI::MemorySmartAI(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

bool MemorySmartAI::checkWin(
    const vector<vector<char>>& cells, char mark) {

    for (int i = 0; i < 3; i++) {

        if (cells[i][0] == mark &&
            cells[i][1] == mark &&
            cells[i][2] == mark) {
            return true;
        }

        if (cells[0][i] == mark &&
            cells[1][i] == mark &&
            cells[2][i] == mark) {
            return true;
        }
    }

    if (cells[0][0] == mark &&
        cells[1][1] == mark &&
        cells[2][2] == mark) {
        return true;
    }

    if (cells[0][2] == mark &&
        cells[1][1] == mark &&
        cells[2][0] == mark) {
        return true;
    }

    return false;
}

int MemorySmartAI::minimax(
    vector<vector<char>>& cells, char turn) {

    char opponent = (symbol == 'X') ? 'O' : 'X';

    if (checkWin(cells, symbol)) {
        return 10;
    }

    if (checkWin(cells, opponent)) {
        return -10;
    }

    int best = (turn == symbol) ? -100 : 100;

    bool found = false;

    char nextTurn = (turn == 'X') ? 'O' : 'X';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (cells[i][j] == ' ') {

                found = true;

                cells[i][j] = turn;

                int score = minimax(cells, nextTurn);

                cells[i][j] = ' ';

                if (turn == symbol) {

                    if (score > best) {
                        best = score;
                    }
                }

                else {

                    if (score < best) {
                        best = score;
                    }
                }
            }
        }
    }

    if (!found) {
        return 0;
    }

    return best;
}

optional<Move<char>> MemorySmartAI::choose_move() {

    if (!get_board_ptr()) {
        return nullopt;
    }

    auto cells = get_board_ptr()->get_board_matrix();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    int bestScore = -100;
    int bestX = -1;
    int bestY = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (cells[i][j] == ' ') {

                cells[i][j] = symbol;

                int score = minimax(cells, opponent);

                cells[i][j] = ' ';

                if (score > bestScore) {

                    bestScore = score;
                    bestX = i;
                    bestY = j;
                }
            }
        }
    }

    if (bestX == -1) {
        return nullopt;
    }

    return Move<char>(bestX, bestY, symbol);
}

// Ne7ayet el goz2 bta3 el Smart AI