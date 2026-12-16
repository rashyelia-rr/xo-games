#pragma once
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class XOdiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char INVALID = '#';
public:

    XOdiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class XODiamondMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& b) const;
    int minimax(bgf::Board<char>& sim_board, int depth,
        int alpha, int beta, bool is_maximizing) const;
public:
    XODiamondMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class XOdiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    XOdiamondConsoleUI();


    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};