#include "FourInRow_Game.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

FourInRowBoard::FourInRowBoard()
    : Board<char>(6, 7, ' ') {
}

bool FourInRowBoard::update_board(const Move<char>& move) {
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (y < 0 || y >= 7) {
        return false;
    }

    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    for (int i = 5; i >= 0; i--) {
        if (board[i][y] == ' ') {
            board[i][y] = symbol;
            n_moves++;
            return true;
        }
    }

    return false;
}

bool FourInRowBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    // Horizontal
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == s &&
                board[i][j + 1] == s &&
                board[i][j + 2] == s &&
                board[i][j + 3] == s) {
                return true;
            }
        }
    }

    // Vertical
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 7; j++) {
            if (board[i][j] == s &&
                board[i + 1][j] == s &&
                board[i + 2][j] == s &&
                board[i + 3][j] == s) {
                return true;
            }
        }
    }

    // Diagonal
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == s &&
                board[i + 1][j + 1] == s &&
                board[i + 2][j + 2] == s &&
                board[i + 3][j + 3] == s) {
                return true;
            }
        }
    }

    // Opposite diagonal
    for (int i = 0; i < 3; i++) {
        for (int j = 3; j < 7; j++) {
            if (board[i][j] == s &&
                board[i + 1][j - 1] == s &&
                board[i + 2][j - 2] == s &&
                board[i + 3][j - 3] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourInRowBoard::is_draw(const Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

vector<Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int j = 0; j < 7; j++) {
        for (int i = 5; i >= 0; i--) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
                break;
            }
        }
    }

    return moves;
}

FourInRowUI::FourInRowUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> FourInRowUI::setup_players() {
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

        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter 1, 2 or 3: ";
        }

        if (choice == 2) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }

        // Hena ekhtyar el Smart AI (Bonus)
        else if (choice == 3) {
            players[i] = make_shared<FourInRowSmartAI>(name, symbol);
        }

        else {
            players[i] = make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN);
        }
    }

    return players;
}

optional<Move<char>> FourInRowUI::get_human_move(
    const Player<char>& player) {

    int y;

    cout << player.get_name() << " ("
        << player.get_symbol() << ")\n";

    cout << "Enter column (0 to 6): ";

    while (!(cin >> y) || y < 0 || y > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid column. Try again: ";
    }

    return Move<char>(0, y, player.get_symbol());
}


// Hena el goz2 bta3 el Smart AI (Bonus)

FourInRowSmartAI::FourInRowSmartAI(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

bool FourInRowSmartAI::checkWin(
    const vector<vector<char>>& cells, char mark) {

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {

            if (cells[i][j] != mark) {
                continue;
            }

            // Horizontal
            if (j + 3 < 7 &&
                cells[i][j + 1] == mark &&
                cells[i][j + 2] == mark &&
                cells[i][j + 3] == mark) {
                return true;
            }

            // Vertical
            if (i + 3 < 6 &&
                cells[i + 1][j] == mark &&
                cells[i + 2][j] == mark &&
                cells[i + 3][j] == mark) {
                return true;
            }

            // Diagonal
            if (i + 3 < 6 && j + 3 < 7 &&
                cells[i + 1][j + 1] == mark &&
                cells[i + 2][j + 2] == mark &&
                cells[i + 3][j + 3] == mark) {
                return true;
            }

            // Opposite diagonal
            if (i + 3 < 6 && j - 3 >= 0 &&
                cells[i + 1][j - 1] == mark &&
                cells[i + 2][j - 2] == mark &&
                cells[i + 3][j - 3] == mark) {
                return true;
            }
        }
    }

    return false;
}

int FourInRowSmartAI::evaluate(
    const vector<vector<char>>& cells) {

    int score = 0;

    char opponent = (symbol == 'X') ? 'O' : 'X';

    // El AI byfdal yel3ab fel nos
    for (int i = 0; i < 6; i++) {
        if (cells[i][3] == symbol) {
            score += 3;
        }
        else if (cells[i][3] == opponent) {
            score -= 3;
        }
    }

    return score;
}

int FourInRowSmartAI::minimax(
    vector<vector<char>>& cells,
    int depth, char turn) {

    char opponent = (symbol == 'X') ? 'O' : 'X';

    if (checkWin(cells, symbol)) {
        return 10000 + depth;
    }

    if (checkWin(cells, opponent)) {
        return -10000 - depth;
    }

    bool full = true;

    for (int j = 0; j < 7; j++) {
        if (cells[0][j] == ' ') {
            full = false;
            break;
        }
    }

    if (full) {
        return 0;
    }

    if (depth == 0) {
        return evaluate(cells);
    }

    int best;

    if (turn == symbol) {
        best = -100000;
    }
    else {
        best = 100000;
    }

    char nextTurn = (turn == 'X') ? 'O' : 'X';

    for (int j = 0; j < 7; j++) {
        for (int i = 5; i >= 0; i--) {

            if (cells[i][j] == ' ') {

                cells[i][j] = turn;

                int score = minimax(
                    cells, depth - 1, nextTurn);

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

                break;
            }
        }
    }

    return best;
}

optional<Move<char>> FourInRowSmartAI::choose_move() {

    if (!get_board_ptr()) {
        return nullopt;
    }

    auto cells = get_board_ptr()->get_board_matrix();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    int bestScore = -100000;
    int bestRow = -1;
    int bestColumn = -1;

    for (int j = 0; j < 7; j++) {
        for (int i = 5; i >= 0; i--) {

            if (cells[i][j] == ' ') {

                cells[i][j] = symbol;

                int score = minimax(cells, 3, opponent);

                cells[i][j] = ' ';

                if (score > bestScore) {
                    bestScore = score;
                    bestRow = i;
                    bestColumn = j;
                }

                break;
            }
        }
    }

    if (bestColumn == -1) {
        return nullopt;
    }

    return Move<char>(bestRow, bestColumn, symbol);
}

// Nehayet el goz2 bta3 el Smart AI