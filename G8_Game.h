#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class g8_board : public bgf::Board<char> {
private:
    bool valid_cell(int r, int c) const;

public:
    g8_board();
    bool update_board(const bgf::Move<char>& m) override;
    bool undo_move(const bgf::Move<char>& m) override;
    unique_ptr<bgf::Board<char>> clone() const override;
    bool is_win(const bgf::Player<char>& p) const override;
    bool is_draw(const bgf::Player<char>& p) const override;
    vector<bgf::Move<char>> get_valid_moves(char s) const override;
};

class g8_ai : public bgf::Player<char> {
private:
    int minimax(bgf::Board<char>& b, int depth, int alpha, int beta, bool max_turn, char me, char opp) const;

public:
    g8_ai(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class g8_ui : public bgf::ConsoleUI<char> {
public:
    g8_ui();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override;
};