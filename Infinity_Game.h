#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <deque>
#include <vector>
#include <memory>
#include <optional>
#include <utility>

using namespace std;

class inf_board : public bgf::Board<char> {
private:
    deque<pair<int, int>> q;

public:
    inf_board();
    bool update_board(const bgf::Move<char>& m) override;
    bool is_win(const bgf::Player<char>& p) const override;
    bool is_draw(const bgf::Player<char>& p) const override;
    vector<bgf::Move<char>> get_valid_moves(char s) const override;
};

class inf_ui : public bgf::ConsoleUI<char> {
public:
    inf_ui();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override;
};