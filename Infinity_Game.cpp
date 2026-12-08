#include "Infinity_Game.h"

using namespace std;

inf_board::inf_board() : bgf::Board<char>(3, 3, '.') {}

bool inf_board::update_board(const bgf::Move<char>& m) {
    int r = m.get_x();
    int c = m.get_y();
    char s = m.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != '.') {
        return false;
    }

    board[r][c] = s;
    q.push_back({r, c});
    n_moves++;

    bool won = false;
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) won = true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) won = true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) won = true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) won = true;

    if (!won && q.size() > 6) {
        auto old = q.front();
        q.pop_front();
        board[old.first][old.second] = '.';
    }

    return true;
}

bool inf_board::is_win(const bgf::Player<char>& p) const {
    char s = p.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;

    return false;
}

bool inf_board::is_draw(const bgf::Player<char>& p) const {
    return false;
}

vector<bgf::Move<char>> inf_board::get_valid_moves(char s) const {
    vector<bgf::Move<char>> v;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == '.') {
                v.emplace_back(i, j, s);
            }
        }
    }
    return v;
}

inf_ui::inf_ui() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> inf_ui::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> ps;
    char syms[2] = {'X', 'O'};

    for (int i = 0; i < 2; ++i) {
        string lbl = "player " + to_string(i + 1) + " (" + syms[i] + ")";
        string nm = prompt_player_name(lbl);
        bgf::PlayerType tp = prompt_player_type(lbl);

        if (tp == bgf::PlayerType::RANDOM ) {
            ps[i] = make_shared<bgf::RandomPlayer<char>>(nm, syms[i]);
        } else {
            ps[i] = make_shared<bgf::Player<char>>(nm, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return ps;
}

optional<bgf::Move<char>> inf_ui::get_human_move(const bgf::Player<char>& p) {
    int r, c;
    cout << p.get_name() << " (" << p.get_symbol() << "), enter row and col (0-2): ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(r, c, p.get_symbol());
}