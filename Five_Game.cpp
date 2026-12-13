#include "Five_Game.h"

FiveBoard::FiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

int FiveBoard::count_windows(const vector<vector<char>>& g, char sym, int need) {
    const int dr[4] = { 0, 1, 1,  1 };  
    const int dc[4] = { 1, 0, 1, -1 };
    int total = 0;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            for (int d = 0; d < 4; ++d) {
                int er = r + 2 * dr[d], ec = c + 2 * dc[d];
                if (er < 0 || er >= 5 || ec < 0 || ec >= 5) continue;

                int mine = 0, blank = 0;
                for (int k = 0; k < 3; ++k) {
                    char v = g[r + k * dr[d]][c + k * dc[d]];
                    if (v == sym) ++mine;
                    else if (v == BLANK) ++blank;
                }
                if (mine == need && mine + blank == 3) ++total;
            }
        }
    }
    return total;
}

bool FiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char s = move.get_symbol();

    if (n_moves >= TOTAL_MOVES) return false;
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (s != 'X' && s != 'O') return false;

    board[x][y] = s;
    ++n_moves;
    return true;
}

bool FiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
 
bool FiveBoard::is_win(const bgf::Player<char>& p) const {
    if (n_moves < TOTAL_MOVES) return false;
    char s = p.get_symbol();
    return count_sequences(board, s) > count_sequences(board, other(s));
}

bool FiveBoard::is_lose(const bgf::Player<char>& p) const {
    if (n_moves < TOTAL_MOVES) return false;
    char s = p.get_symbol();
    return count_sequences(board, s) < count_sequences(board, other(s));
}

bool FiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == TOTAL_MOVES &&
           count_sequences(board, 'X') == count_sequences(board, 'O');
}

unique_ptr<bgf::Board<char>> FiveBoard::clone() const {
    return make_unique<FiveBoard>(*this);
}

vector<bgf::Move<char>> FiveBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

FiveMinimaxPlayer::FiveMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int FiveMinimaxPlayer::evaluate(const FiveBoard& sim) const {
    const auto& g = sim.get_board_matrix();
    char opp = FiveBoard::other(symbol);

    int mine   = FiveBoard::count_sequences(g, symbol);
    int theirs = FiveBoard::count_sequences(g, opp);

    if (sim.get_n_moves() == FiveBoard::TOTAL_MOVES)
        return 1000 * (mine - theirs);

    int myChances    = FiveBoard::count_pairs(g, symbol);
    int theirChances = FiveBoard::count_pairs(g, opp);
    return 10 * (mine - theirs) + (myChances - theirChances);
}


int FiveMinimaxPlayer::minimax(FiveBoard& sim, int depth, int alpha, int beta) const {
    if (depth == 0 || sim.get_n_moves() == FiveBoard::TOTAL_MOVES)
        return evaluate(sim);

    char turn = (sim.get_n_moves() % 2 == 0) ? 'X' : 'O';
    bool maximizing = (turn == symbol);
    int best = maximizing ? -1000000 : 1000000;

    for (const auto& move : sim.get_valid_moves(turn)) {
        sim.update_board(move);
        int score = minimax(sim, depth - 1, alpha, beta);
        sim.undo_move(move);

        if (maximizing) {
            best = max(best, score);
            alpha = max(alpha, best);
        } else {
            best = min(best, score);
            beta = min(beta, best);
        }
        if (beta <= alpha) break;                    
    }
    return best;
}

optional<bgf::Move<char>> FiveMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return nullopt;

    unique_ptr<bgf::Board<char>> copy = real->clone();  
    if (!copy) return nullopt;
    FiveBoard& sim = static_cast<FiveBoard&>(*copy);

    int best_score = -1000000;
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& move : sim.get_valid_moves(symbol)) {
        sim.update_board(move);
        int score = minimax(sim, DEPTH - 1, best_score, 1000000);
        sim.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


FiveConsoleUI::FiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

void FiveConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    cout << "Score  X: " << FiveBoard::count_sequences(matrix, 'X')
         << "   O: "     << FiveBoard::count_sequences(matrix, 'O') << "\n";
}

array<shared_ptr<bgf::Player<char>>, 2> FiveConsoleUI::setup_players() {
    auto create = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<FiveMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return { create("Player X", 'X'), create("Player O", 'O') };
}

optional<bgf::Move<char>> FiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
