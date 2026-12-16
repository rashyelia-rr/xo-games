#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class g7_board : public bgf::Board<char> {
public:
    g7_board();
    bool update_board(const bgf::Move<char>& m) override;
    bool undo_move(const bgf::Move<char>& m) override;
    unique_ptr<bgf::Board<char>> clone() const override;
    bool is_win(const bgf::Player<char>& p) const override;
    bool is_draw(const bgf::Player<char>& p) const override;
    vector<bgf::Move<char>> get_valid_moves(char s) const override;
};

class g7_ai : public bgf::Player<char> {
private:
    int eval(const bgf::Board<char>& b, char me, char opp) const;
    int minimax(bgf::Board<char>& b, int depth, int alpha, int beta, bool max_turn, char me, char opp) const;

public:
    g7_ai(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class g7_ui : public bgf::ConsoleUI<char> {
public:
    g7_ui();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override;
};