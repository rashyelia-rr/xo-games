#include "xo13.h"
#include <algorithm>
#include <iostream>
#include <limits>

XOmemoryBoard::XOmemoryBoard() 
	:bgf::Board<char>(3, 3, BLANK) {
}

bool XOmemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    last_x = x;
    last_y = y;
    ++n_moves;
    return true;
}

std::vector <std::vector<char>> XOmemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display(
        rows, std::vector<char>(columns, BLANK)
    );
    if (last_x != -1 && last_y != -1) {
        display[last_x][last_y] = board[last_x][last_y];
    }
    return display;
}

bool XOmemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();


    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s 
            && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s 
            && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s 
        && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s 
        && board[2][0] == s);
}


bool XOmemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> XOmemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}



// ==================== XOmemoryConsoleUI ====================

XOmemoryConsoleUI::XOmemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOmemoryConsoleUI::setup_players() {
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


std::optional<bgf::Move<char>> XOmemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";


    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    human_x = x;
    human_y = y;

    return bgf::Move<char>(x, y, player.get_symbol());
}

void XOmemoryConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix
) const {

    int x = -1;
    int y = -1;
    char symbol = ' ';

    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {

            if (matrix[i][j] != ' ') {
                x = i;
                y = j;
                symbol = matrix[i][j];
            }
        }
    }

    if (x != -1 && (x != human_x || y != human_y)) {
        std::cout << "\nRandom Player (" << symbol
            << ") chose cell (" << x << ", " << y << ").\n";

        std::cout << "Remember this position!\n";
    }

    human_x = -1;
    human_y = -1;

    std::vector<std::vector<char>> hidden(
        3, std::vector<char>(3, ' ')
    );

    bgf::ConsoleUI<char>::display_board_matrix(hidden);
}