#include "Diamond_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>

XOdiamondBoard::XOdiamondBoard()
    :bgf::Board<char>(7, 7, BLANK) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (abs(i - 3) + abs(j - 3) > 3) {
                board[i][j] = INVALID;
            }
        }
    }
}

bool XOdiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool win(int x,int y) {

}

bool XOdiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };

    bool has_three[4] = { false, false, false, false };
    bool has_four[4] = { false, false, false, false };

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {

            if (board[i][j] != s)
                continue;

            for (int d = 0; d < 4; d++) {
                bool three = true;
                for (int k = 0; k < 3; k++) {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (!in_bounds(x, y) || board[x][y] != s) {
                        three = false;
                        break;
                    }
                }

                if (three)
                    has_three[d] = true;
                bool four = true;

                for (int k = 0; k < 4; k++) {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (!in_bounds(x, y) || board[x][y] != s) {
                        four = false;
                        break;
                    }
                }

                if (four)
                    has_four[d] = true;
            }
        }
    }
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (i != j && has_three[i] && has_four[j])
                return true;
        }
    }
    return false;
}


bool XOdiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win();
}

std::vector<bgf::Move<char>> XOdiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}



// ==================== XOdiamondConsoleUI ====================

XOdiamondConsoleUI::XOdiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOdiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };


    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> XOdiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";


    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
