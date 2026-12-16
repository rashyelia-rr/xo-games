#pragma once

#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <utility>

class SusBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int countp1 = 0;
    int countp2 = 0;
    int check_sus(int x, int y)const;
public:
    SusBoard();


    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;

    int get_score(char symbol) const { return symbol == 'S' ? countp1 : countp2; }
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class SusConsoleUI : public bgf::ConsoleUI<char> {
public:
    SusConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;


    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class SusMinimaxPlayer : public bgf::Player<char> {
private:
   std::pair<int,double> minimax(SusBoard& board, bool myTurn);
public:
    SusMinimaxPlayer(std::string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}
    std::optional<bgf::Move<char>> choose_move() override;
};