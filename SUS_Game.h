#pragma once

#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

class SUSBoard : public Board<char> {
private:
    int scoreS = 0;
    int scoreU = 0;

    int countSUS() const;

public:
    SUSBoard();

    bool update_board(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_lose(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;

    int getScoreS() const {
        return scoreS;
    }

    int getScoreU() const {
        return scoreU;
    }
};


// Hena el goz2 bta3 el Smart AI (Bonus)

class SUSSmartAI : public Player<char> {
private:
    int countPatterns(const vector<vector<char>>& cells);

    int minimax(vector<vector<char>>& cells, char turn);

public:
    SUSSmartAI(string name, char symbol);

    optional<Move<char>> choose_move() override;
};


// Nehayet el goz2 bta3 el Smart AI


class SUSUI : public ConsoleUI<char> {
private:
    const SUSBoard* gameBoard;

public:
    SUSUI(const SUSBoard* gameBoard);

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(
        const Player<char>& player) override;

    void display_board_matrix(
        const vector<vector<char>>& matrix) const override;
};