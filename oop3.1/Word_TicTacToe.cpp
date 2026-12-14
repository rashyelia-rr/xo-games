#include "Word_TicTacToe.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <limits>

using namespace std;

// ==================== Board ====================
wordBoard::wordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    ifstream file ("dic.txt");
    string word;
    while (file >> word)
    {
        dic.insert(word);
    }
}
bool wordBoard::is_valid_word(const std::string& word)const{

    return dic.find(word) != dic.end();
}

bool wordBoard::is_filled(char a , char b, char c)const{
    return a!=BLANK && b!=BLANK && c!=BLANK;
}

bool wordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    sym=toupper(sym);

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 'A' || sym > 'Z') {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool wordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool wordBoard::is_win(const bgf::Player<char>& player) const{
    for(int i = 0; i < 3 ; i++){
        if(is_filled(board[i][0], board[i][1], board[i][2])){     //row
            string w;
            w+= board[i][0];
            w+= board[i][1];
            w+= board[i][2];
            if(is_valid_word(w)){
                return true;
            }    
        }

        if(is_filled(board[0][i] , board[1][i] ,  board[2][i])){     //column
            string w;
            w+= board[0][i];
            w+= board[1][i];
            w+= board[2][i];
            if(is_valid_word(w)){
                return true;
            }
        }
    }

    if(is_filled(board[0][0] , board[1][1] ,  board[2][2])){       //+ve diagonal
        string w;
        w+= board[0][0];
        w+= board[1][1];
        w+= board[2][2];
        if(is_valid_word(w)){
            return true;
        }
    } 
    if(is_filled(board[0][2] , board[1][1] ,  board[2][0])){       //-ve diagonal
        string w;
        w+= board[0][2];
        w+= board[1][1];
        w+= board[2][0];
        if(is_valid_word(w)){
            return is_valid_word(w);
        }
    }
    return false; 
}


bool wordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::unique_ptr<bgf::Board<char>> wordBoard::clone() const {
    return std::make_unique<wordBoard>(*this);
}

std::vector<bgf::Move<char>> wordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(26*(9 - n_moves));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for(char c ='A';c<='Z';c++)
                moves.emplace_back(i, j, c);
            }
        }
    }
    return moves;
}

// ==================== ConsoleUI ====================

wordConsoleUI::wordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> wordConsoleUI::setup_players() {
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
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> wordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << " enter row, column and letter: ";

    while (!(std::cin >> x >> y >> letter) ||
     x < 0 || x > 2 || y < 0 || y > 2 ||
     ((letter < 'A' || letter > 'Z' ) && (letter < 'a' || letter > 'z'))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter row , column (0,2) and a letter: ";
    }

    return bgf::Move<char>(x, y, letter);
}