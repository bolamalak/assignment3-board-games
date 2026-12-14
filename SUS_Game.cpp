#include "SUS_Game.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

SUSBoard::SUSBoard() : Board<char>(3, 3, ' ') {
}

int SUSBoard::countSUS() const {
    int count = 0;

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == 'S' &&
            board[i][1] == 'U' &&
            board[i][2] == 'S') {
            count++;
        }

        if (board[0][i] == 'S' &&
            board[1][i] == 'U' &&
            board[2][i] == 'S') {
            count++;
        }
    }

    if (board[0][0] == 'S' &&
        board[1][1] == 'U' &&
        board[2][2] == 'S') {
        count++;
    }

    if (board[0][2] == 'S' &&
        board[1][1] == 'U' &&
        board[2][0] == 'S') {
        count++;
    }

    return count;
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != ' ') {
        return false;
    }

    if (symbol != 'S' && symbol != 'U') {
        return false;
    }

    int oldCount = countSUS();

    board[x][y] = symbol;
    n_moves++;

    int newCount = countSUS();
    int points = newCount - oldCount;

    if (symbol == 'S') {
        scoreS += points;
    }
    else {
        scoreU += points;
    }

    return true;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves != 9) {
        return false;
    }

    if (player.get_symbol() == 'S') {
        return scoreS > scoreU;
    }

    return scoreU > scoreS;
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves != 9) {
        return false;
    }

    if (player.get_symbol() == 'S') {
        return scoreS < scoreU;
    }

    return scoreU < scoreS;
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && scoreS == scoreU;
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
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

SUSUI::SUSUI(const SUSBoard* gameBoard)
    : ConsoleUI<char>(3), gameBoard(gameBoard) {
}

// Hena 3ard el board wel score fel UI

void SUSUI::display_board_matrix(
    const vector<vector<char>>& matrix) const {

    ConsoleUI<char>::display_board_matrix(matrix);

    if (gameBoard != nullptr) {
        cout << "\nScore S: "
            << gameBoard->getScoreS() << endl;

        cout << "Score U: "
            << gameBoard->getScoreU() << endl;
    }
}

array<shared_ptr<Player<char>>, 2> SUSUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        char symbol;

        if (i == 0) {
            symbol = 'S';
        }
        else {
            symbol = 'U';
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
            players[i] = make_shared<SUSSmartAI>(name, symbol);
        }

        else {
            players[i] = make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN);
        }
    }

    return players;
}

optional<Move<char>> SUSUI::get_human_move(
    const Player<char>& player) {

    int x, y;

    cout << player.get_name() << " ("
        << player.get_symbol() << ")\n";

    cout << "Enter row and column (0 to 2): ";

    while (!(cin >> x >> y) ||
        x < 0 || x > 2 || y < 0 || y > 2) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Try again: ";
    }

    return Move<char>(x, y, player.get_symbol());
}


// Hena el goz2 bta3 el Smart AI (Bonus)

SUSSmartAI::SUSSmartAI(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

int SUSSmartAI::countPatterns(
    const vector<vector<char>>& cells) {

    int count = 0;

    for (int i = 0; i < 3; i++) {
        if (cells[i][0] == 'S' &&
            cells[i][1] == 'U' &&
            cells[i][2] == 'S') {
            count++;
        }

        if (cells[0][i] == 'S' &&
            cells[1][i] == 'U' &&
            cells[2][i] == 'S') {
            count++;
        }
    }

    if (cells[0][0] == 'S' &&
        cells[1][1] == 'U' &&
        cells[2][2] == 'S') {
        count++;
    }

    if (cells[0][2] == 'S' &&
        cells[1][1] == 'U' &&
        cells[2][0] == 'S') {
        count++;
    }

    return count;
}

int SUSSmartAI::minimax(
    vector<vector<char>>& cells, char turn) {

    int best = (turn == symbol) ? -100 : 100;
    bool found = false;

    char nextTurn = (turn == 'S') ? 'U' : 'S';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (cells[i][j] == ' ') {
                found = true;

                int before = countPatterns(cells);

                cells[i][j] = turn;

                int points = countPatterns(cells) - before;

                int value = minimax(cells, nextTurn);

                cells[i][j] = ' ';

                if (turn == symbol) {
                    value += points;

                    if (value > best) {
                        best = value;
                    }
                }
                else {
                    value -= points;

                    if (value < best) {
                        best = value;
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

optional<Move<char>> SUSSmartAI::choose_move() {

    if (!get_board_ptr()) {
        return nullopt;
    }

    auto cells = get_board_ptr()->get_board_matrix();

    int bestScore = -100;
    int bestX = -1;
    int bestY = -1;

    char opponent = (symbol == 'S') ? 'U' : 'S';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (cells[i][j] == ' ') {

                int before = countPatterns(cells);

                cells[i][j] = symbol;

                int points = countPatterns(cells) - before;

                int score = points + minimax(cells, opponent);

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