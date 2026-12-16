#include "G8_Game.h"

using namespace std;

g8_board::g8_board() : bgf::Board<char>(3, 5, ' ') {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (valid_cell(i, j)) {
                board[i][j] = '.';
            }
        }
    }
}

bool g8_board::valid_cell(int r, int c) const {
    if (r == 0) return c == 2;
    if (r == 1) return c >= 1 && c <= 3;
    if (r == 2) return c >= 0 && c <= 4;
    return false;
}

bool g8_board::update_board(const bgf::Move<char>& m) {
    int r = m.get_x();
    int c = m.get_y();
    char s = m.get_symbol();

    if (!in_bounds(r, c) || !valid_cell(r, c) || board[r][c] != '.') {
        return false;
    }

    board[r][c] = s;
    n_moves++;
    return true;
}

bool g8_board::undo_move(const bgf::Move<char>& m) {
    int r = m.get_x();
    int c = m.get_y();
    char s = m.get_symbol();

    if (!in_bounds(r, c) || !valid_cell(r, c) || board[r][c] != s) {
        return false;
    }

    board[r][c] = '.';
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> g8_board::clone() const {
    return make_unique<g8_board>(*this);
}

bool g8_board::is_win(const bgf::Player<char>& p) const {
    char s = p.get_symbol();

    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;
    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;

    for (int j = 0; j <= 2; ++j) {
        if (board[2][j] == s && board[2][j + 1] == s && board[2][j + 2] == s) return true;
    }

    return false;
}

bool g8_board::is_draw(const bgf::Player<char>& p) const {
    return n_moves == 9 && !is_win(p);
}

vector<bgf::Move<char>> g8_board::get_valid_moves(char s) const {
    vector<bgf::Move<char>> v;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (valid_cell(i, j) && board[i][j] == '.') {
                v.emplace_back(i, j, s);
            }
        }
    }
    return v;
}

g8_ai::g8_ai(string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int g8_ai::minimax(bgf::Board<char>& b, int depth, int alpha, int beta, bool max_turn, char me, char opp) const {
    bgf::Player<char> p_me("me", me, bgf::PlayerType::AI);
    bgf::Player<char> p_opp("opp", opp, bgf::PlayerType::AI);

    if (b.is_win(p_me)) return 100 - depth;
    if (b.is_win(p_opp)) return -100 + depth;
    if (b.is_draw(p_me)) return 0;

    char cur = max_turn ? me : opp;
    auto moves = b.get_valid_moves(cur);
    if (moves.empty()) return 0;

    if (max_turn) {
        int best = -1e9;
        for (const auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth + 1, alpha, beta, false, me, opp);
            b.undo_move(m);
            best = max(best, val);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = 1e9;
        for (const auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth + 1, alpha, beta, true, me, opp);
            b.undo_move(m);
            best = min(best, val);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

optional<bgf::Move<char>> g8_ai::choose_move() {
    const bgf::Board<char>* b_ptr = get_board_ptr();
    if (!b_ptr) return nullopt;

    auto cloned = b_ptr->clone();
    if (!cloned) return nullopt;

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    auto moves = cloned->get_valid_moves(me);
    if (moves.empty()) return nullopt;

    int best_val = -1e9;
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        cloned->update_board(m);
        int val = minimax(*cloned, 0, -1e9, 1e9, false, me, opp);
        cloned->undo_move(m);
        if (val > best_val) {
            best_val = val;
            best_move = m;
        }
    }

    return best_move;
}

g8_ui::g8_ui() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> g8_ui::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> ps;
    char syms[2] = {'X', 'O'};

    for (int i = 0; i < 2; ++i) {
        string lbl = "player " + to_string(i + 1) + " (" + syms[i] + ")";
        string nm = prompt_player_name(lbl);
        bgf::PlayerType tp = prompt_player_type(lbl);

        if (tp == bgf::PlayerType::RANDOM) {
            ps[i] = make_shared<bgf::RandomPlayer<char>>(nm, syms[i]);
        } else if (tp == bgf::PlayerType::AI) {
            ps[i] = make_shared<g8_ai>(nm, syms[i]);
        } else {
            ps[i] = make_shared<bgf::Player<char>>(nm, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return ps;
}

optional<bgf::Move<char>> g8_ui::get_human_move(const bgf::Player<char>& p) {
    int r, c;
    cout << p.get_name() << " (" << p.get_symbol() << "), enter row (0-2) and col (0-4): ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(r, c, p.get_symbol());
}