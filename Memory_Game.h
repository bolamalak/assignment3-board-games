#pragma once

#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

class MemoryBoard : public Board<char> {
public:
    MemoryBoard();

    bool update_board(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;

    vector<vector<char>> get_display_matrix() const override;
};

// Hena el goz2 bta3 el Smart AI

class MemorySmartAI : public Player<char> {
private:
    bool checkWin(
        const vector<vector<char>>& cells,
        char mark);

    int minimax(
        vector<vector<char>>& cells,
        char turn);

public:
    MemorySmartAI(string name, char symbol);

    optional<Move<char>> choose_move() override;
};

// Ne7ayet el goz2 bta3 el Smart AI

class MemoryUI : public ConsoleUI<char> {
public:
    MemoryUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(
        const Player<char>& player) override;
};