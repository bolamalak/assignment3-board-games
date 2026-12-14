#pragma once
#include "BoardGame_Framework.h"
#include <unordered_set>
using namespace std;

class WordBoard : public bgf::Board<char> {
    shared_ptr<unordered_set<string>> dict;  
    bool loaded = false;

public:
    static constexpr char BLANK = ' ';
    static constexpr bool ALLOW_REVERSE = true; 

    WordBoard(const string& dictionary_path = "dic.txt");

    bool dictionary_loaded() const { return loaded; }
    bool has_word() const;                  

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;          // للـ Smart AI
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    unique_ptr<bgf::Board<char>> clone() const override;           // للـ Smart AI
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== Smart AI ====================
class WordSmartPlayer : public bgf::Player<char> {
    mt19937 rng{ random_device{}() };

    int score_move(WordBoard& sim, const bgf::Move<char>& move) const;
    bool opponent_can_win(WordBoard& sim) const;

public:
    WordSmartPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

// ==================== Console UI ====================
class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
