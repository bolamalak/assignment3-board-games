#pragma once
#include "BoardGame_Framework.h"
using namespace std;

class FiveBoard : public bgf::Board<char>
{
public:
    static constexpr char BLANK = ' ';
    static constexpr int TOTAL_MOVES = 24;

    FiveBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    static int count_windows(const vector<vector<char>> &g, char sym, int need);
    static int count_sequences(const vector<vector<char>> &g, char sym) { return count_windows(g, sym, 3); }
    static int count_pairs(const vector<vector<char>> &g, char sym) { return count_windows(g, sym, 2); }
    static char other(char sym) { return sym == 'X' ? 'O' : 'X'; }
};

class FiveMinimaxPlayer : public bgf::Player<char>
{
    static constexpr int DEPTH = 4;
    int evaluate(const FiveBoard &sim) const;
    int minimax(FiveBoard &sim, int depth, int alpha, int beta) const;

public:
    FiveMinimaxPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class FiveConsoleUI : public bgf::ConsoleUI<char>
{
public:
    FiveConsoleUI();
    void display_board_matrix(const vector<vector<char>> &matrix) const override;
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
