#include "G7_Game.h"

using namespace std;

g7_board::g7_board() : bgf::Board<char>(4, 4, '.') {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool g7_board::update_board(const bgf::Move<char>& m) {
    if (!m.has_origin()) {
        return false;
    }

    int fr = m.get_from_x().value();
    int fc = m.get_from_y().value();
    int r = m.get_x();
    int c = m.get_y();
    char s = m.get_symbol();

    if (!in_bounds(fr, fc) || !in_bounds(r, c)) {
        return false;
    }

    if (board[fr][fc] != s || board[r][c] != '.') {
        return false;
    }

    int dr = abs(r - fr);
    int dc = abs(c - fc);
    if (dr + dc != 1) {
        return false;
    }

    board[fr][fc] = '.';
    board[r][c] = s;
    n_moves++;
    return true;
}

bool g7_board::undo_move(const bgf::Move<char>& m) {
    if (!m.has_origin()) {
        return false;
    }

    int fr = m.get_from_x().value();
    int fc = m.get_from_y().value();
    int r = m.get_x();
    int c = m.get_y();
    char s = m.get_symbol();

    if (!in_bounds(fr, fc) || !in_bounds(r, c)) {
        return false;
    }

    if (board[r][c] != s || board[fr][fc] != '.') {
        return false;
    }

    board[r][c] = '.';
    board[fr][fc] = s;
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> g7_board::clone() const {
    return make_unique<g7_board>(*this);
}

bool g7_board::is_win(const bgf::Player<char>& p) const {
    char s = p.get_symbol();

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) return true;
            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s) return true;
        }
    }

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) return true;
            if (board[i][j + 2] == s && board[i + 1][j + 1] == s && board[i + 2][j] == s) return true;
        }
    }

    return false;
}

bool g7_board::is_draw(const bgf::Player<char>& p) const {
    return false;
}

vector<bgf::Move<char>> g7_board::get_valid_moves(char s) const {
    vector<bgf::Move<char>> v;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] == s) {
                for (int k = 0; k < 4; ++k) {
                    int nr = i + dr[k];
                    int nc = j + dc[k];
                    if (in_bounds(nr, nc) && board[nr][nc] == '.') {
                        v.emplace_back(nr, nc, s, i, j);
                    }
                }
            }
        }
    }
    return v;
}

g7_ai::g7_ai(string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int g7_ai::eval(const bgf::Board<char>& b, char me, char opp) const {
    int score = 0;
    const auto& g = b.get_board_matrix();

    auto line_val = [&](char a, char c1, char c2) {
        int m_cnt = (a == me) + (c1 == me) + (c2 == me);
        int o_cnt = (a == opp) + (c1 == opp) + (c2 == opp);
        if (m_cnt > 0 && o_cnt == 0) {
            if (m_cnt == 2) score += 12;
            else if (m_cnt == 1) score += 2;
        } else if (o_cnt > 0 && m_cnt == 0) {
            if (o_cnt == 2) score -= 14;
            else if (o_cnt == 1) score -= 2;
        }
    };

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            line_val(g[i][j], g[i][j + 1], g[i][j + 2]);
            line_val(g[j][i], g[j + 1][i], g[j + 2][i]);
        }
    }

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            line_val(g[i][j], g[i + 1][j + 1], g[i + 2][j + 2]);
            line_val(g[i][j + 2], g[i + 1][j + 1], g[i + 2][j]);
        }
    }

    for (int i = 1; i <= 2; ++i) {
        for (int j = 1; j <= 2; ++j) {
            if (g[i][j] == me) score += 3;
            else if (g[i][j] == opp) score -= 3;
        }
    }

    return score;
}

int g7_ai::minimax(bgf::Board<char>& b, int depth, int alpha, int beta, bool max_turn, char me, char opp) const {
    bgf::Player<char> p_me("me", me, bgf::PlayerType::AI);
    bgf::Player<char> p_opp("opp", opp, bgf::PlayerType::AI);

    if (b.is_win(p_me)) return 1000 + depth;
    if (b.is_win(p_opp)) return -1000 - depth;
    if (depth == 0) return eval(b, me, opp);

    char cur = max_turn ? me : opp;
    auto moves = b.get_valid_moves(cur);
    if (moves.empty()) return 0;

    if (max_turn) {
        int best = -1e9;
        for (const auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth - 1, alpha, beta, false, me, opp);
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
            int val = minimax(b, depth - 1, alpha, beta, true, me, opp);
            b.undo_move(m);
            best = min(best, val);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

optional<bgf::Move<char>> g7_ai::choose_move() {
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
        int val = minimax(*cloned, 5, -1e9, 1e9, false, me, opp);
        cloned->undo_move(m);
        if (val > best_val) {
            best_val = val;
            best_move = m;
        }
    }

    return best_move;
}

g7_ui::g7_ui() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> g7_ui::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> ps;
    char syms[2] = {'X', 'O'};

    for (int i = 0; i < 2; ++i) {
        string lbl = "player " + to_string(i + 1) + " (" + syms[i] + ")";
        string nm = prompt_player_name(lbl);
        bgf::PlayerType tp = prompt_player_type(lbl);

        if (tp == bgf::PlayerType::RANDOM) {
            ps[i] = make_shared<bgf::RandomPlayer<char>>(nm, syms[i]);
        } else if (tp == bgf::PlayerType::AI) {
            ps[i] = make_shared<g7_ai>(nm, syms[i]);
        } else {
            ps[i] = make_shared<bgf::Player<char>>(nm, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return ps;
}

optional<bgf::Move<char>> g7_ui::get_human_move(const bgf::Player<char>& p) {
    int fr, fc, r, c;
    cout << p.get_name() << " (" << p.get_symbol() << "), enter from_row from_col to_row to_col (0-3): ";
    if (!(cin >> fr >> fc >> r >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(r, c, p.get_symbol(), fr, fc);
}