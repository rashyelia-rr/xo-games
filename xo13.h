#pragma once
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class XOmemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int last_x = -1;
    int last_y = -1;

public:

    XOmemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;


    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class XOmemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    mutable int human_x = -1;
    mutable int human_y = -1;
    XOmemoryConsoleUI();

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix
    ) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};