#pragma once

#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

class FourInRowBoard : public Board<char> {
public:
    FourInRowBoard();

    bool update_board(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;
};

// Hena el goz2 bta3 el Smart AI (Bonus)

class FourInRowSmartAI : public Player<char> {
private:

    bool checkWin(const vector<vector<char>>& cells,
        char mark);

    int evaluate(const vector<vector<char>>& cells);

    int minimax(vector<vector<char>>& cells,
        int depth, char turn);

public:

    FourInRowSmartAI(string name, char symbol);

    optional<Move<char>> choose_move() override;
};

// Nehayet el goz2 bta3 el Smart AI

class FourInRowUI : public ConsoleUI<char> {
public:
    FourInRowUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(
        const Player<char>& player) override;
};