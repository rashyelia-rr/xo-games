#include"5x5_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== Board ====================
FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves>=24) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveBoard::count_sequences(char symbol)const{
    int count=0;

    for(int i=0;i<5;i++){                                 //horizontal
        for(int j=0;j<3;j++){
            if(board[i][j] == symbol &&
               board[i][j+1] == symbol &&
               board[i][j+2] == symbol){
                count++;
            }
        }
    }

    for(int j=0;j<5;j++){                                 //vertical
        for(int i=0;i<3;i++){
            if(board[i][j] == symbol &&
               board[i+1][j] == symbol &&
               board[i+2][j] == symbol){
                count++;
            }
        }
    }

    for(int i=0;i<3;i++){                                 //+ve diagonal
        for(int j=0;j<3;j++){
            if(board[i][j] == symbol &&
               board[i+1][j+1] == symbol &&
               board[i+2][j+2] == symbol){
                count++;
            }
        }
    }

    for(int i=0;i<3;i++){                                 //-ve diagonal
        for(int j=4;j>=2;j--){
            if(board[i][j] == symbol &&
               board[i+1][j-1] == symbol &&
               board[i+2][j-2] == symbol){
                count++;
            }
        }
    }
    return count;
}


bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves!=24){
        return false;
    }

    char playerSymbol = player.get_symbol();
    int playerCount=count_sequences(playerSymbol);

    char opponentSymbol = (playerSymbol=='X')?'O':'X';
    int opponentCount = count_sequences(opponentSymbol);

    return playerCount > opponentCount;   
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const{
    if (n_moves!=24){
        return false;
    }

    char playerSymbol = player.get_symbol();
    int playerCount=count_sequences(playerSymbol);

    char opponentSymbol = (playerSymbol=='X')?'O':'X';
    int opponentCount = count_sequences(opponentSymbol);
    return playerCount < opponentCount; 

}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 24 && !is_win(player) && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
     
    if(n_moves>=24){
        return moves;
    }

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

// ==================== ConsoleUI ====================
FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}