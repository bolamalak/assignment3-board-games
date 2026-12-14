#include "Word_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>

WordBoard::WordBoard(const string& dictionary_path)
    : bgf::Board<char>(3, 3, BLANK),
      dict(make_shared<unordered_set<string>>()) {

    ifstream file(dictionary_path);
    if (!file) file.open("../" + dictionary_path);
    if (!file) return;                

    string word;
    while (file >> word) {                  
        for (char& ch : word) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (word.size() == 3) dict->insert(word);
    }
    loaded = !dict->empty();
}

bool WordBoard::has_word() const {
    static const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}}, 
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},  
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}                        
    };

    for (const auto& l : lines) {
        char a = board[l[0][0]][l[0][1]];
        char b = board[l[1][0]][l[1][1]];
        char c = board[l[2][0]][l[2][1]];
        if (a == BLANK || b == BLANK || c == BLANK) continue;

        string w = { a, b, c };
        if (dict->count(w)) return true;

        if (ALLOW_REVERSE) {
            reverse(w.begin(), w.end());
            if (dict->count(w)) return true;
        }
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char ch = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (ch < 'A' || ch > 'Z') return false;       

    board[x][y] = ch;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    return has_word();
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word();
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == BLANK)
                for (char ch = 'A'; ch <= 'Z'; ++ch)
                    moves.emplace_back(i, j, ch);
    return moves;
}


WordSmartPlayer::WordSmartPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

bool WordSmartPlayer::opponent_can_win(WordBoard& sim) const {
    for (const auto& reply : sim.get_valid_moves(' ')) {
        sim.update_board(reply);
        bool wins = sim.has_word();
        sim.undo_move(reply);
        if (wins) return true;
    }
    return false;
}

// تقييم حركة (Minimax بعمق 2):
//  +1 = الحركة دي بتكون كلمة (أكسب فورا)
//  -1 = بعدها الخصم يقدر يكون كلمة (أخسر)
//   0 = حركة آمنة
int WordSmartPlayer::score_move(WordBoard& sim, const bgf::Move<char>& move) const {
    sim.update_board(move);

    int score;
    if (sim.has_word())             score = 1;
    else if (opponent_can_win(sim)) score = -1;
    else                            score = 0;

    sim.undo_move(move);
    return score;
}

optional<bgf::Move<char>> WordSmartPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return nullopt;

    unique_ptr<bgf::Board<char>> copy = real->clone(); 
    if (!copy) return nullopt;
    WordBoard& sim = static_cast<WordBoard&>(*copy);

    vector<bgf::Move<char>> best_moves;               
    int best_score = -2;

    for (const auto& move : sim.get_valid_moves(symbol)) {
        int score = score_move(sim, move);
        if (score == 1) return move;                     // فوز فوري

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
        }
        if (score == best_score) best_moves.push_back(move);
    }

    if (best_moves.empty()) return nullopt;
    uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];                   
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    cout << "\nWord Tic-Tac-Toe: place any letter. The first player to form a valid\n"
         << "3-letter word (row, column or diagonal) wins.\n\n";

    auto create = [this](const string& label, char id) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, id);
        case bgf::PlayerType::AI:
            return make_shared<WordSmartPlayer>(name, id);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, id, bgf::PlayerType::HUMAN);
        }
    };
    return { create("Player 1", '1'), create("Player 2", '2') };
}

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    cout << "\n" << player.get_name()
         << ", enter row, column and a letter (example: 1 2 C): ";

    while (!(cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(static_cast<unsigned char>(letter))) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row (0-2), column (0-2) and a letter: ";
    }
    return bgf::Move<char>(x, y, letter);
}
