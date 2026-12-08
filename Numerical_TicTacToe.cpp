#include"Numerical_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== Board ====================
NumericalBoard::NumericalBoard()
    :bgf::Board<int>(3,3,blank){
    }

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != blank) {
        return false;
    }
    if (sym < 1 || sym > 9){
        return false;
    }

    if (used[sym-1]==true){
        return false;
    }
    
    int player=(n_moves % 2==0)? 1:2;
    if(player==1 && sym%2==0){
        return false;
    }
    if(player==2 && sym%2!=0){
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    used[sym-1]=true;
    return true;
}
bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == blank) {
        return false;
    }
    int sym  = board[x][y];
    used[sym-1]=false;
    board[x][y] = blank;
    --n_moves;
    return true;
}

bool sum15(int a, int b, int c){
        return a !=0 && b != 0 && c!=0 && a + b + c == 15;
}

bool NumericalBoard::is_win(const bgf::Player<int>&player)const{
    for (int i = 0; i < 3; ++i){
        if(sum15(board[i][0], board[i][1], board[i][2])|| 
          sum15(board[0][i], board[1][i], board[2][i])){   
          return true;
        }
    }
    return sum15(board[0][0], board[1][1], board[2][2]) || 
           sum15(board[0][2], board[1][1], board[2][0]) ; 
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    if(symbol !=1 && symbol != 2){
        return moves;
    }
    int start=(symbol==1)?1:2;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == blank) {
                    for(int n = start; n <= 9 ; n += 2){
                        if(used[n-1] == false){
                        moves.emplace_back(i, j, n);
                        }
                    }
                }
            }
        }
    return moves;
}

// ==================== ConsoleUI ====================
NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(2) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (odd numbers)", 1),
        create_player("Player 2 (even numbers)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, n;
    
    while(true){

        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";
        if(player.get_symbol()==1){
            std::cout<<" \n Enter an odd number (1,3,5,7,9) \n ";
        } 

        if(player.get_symbol()==2){
            std::cout<<" \n Enter an even number (2,4,6,8) \n ";
        }   
        
        if(!(std::cin >> x >> y >> n) ||
            x < 0 || x > 2 ||
            y < 0 || y > 2 ||
            n < 1 || n > 9){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter row (0-2), coulmn (0-2), number (1-9): ";
            continue;}

        auto valid_moves = player.get_board_ptr()->get_valid_moves(player.get_symbol());
        for (int i=0 ; i< valid_moves.size(); i++){
            if (x == valid_moves[i].get_x() &&
                y == valid_moves[i].get_y() &&
                n == valid_moves[i].get_symbol()){
                return bgf::Move<int>(x, y, n);
            }
        }  
        std::cout<<"Invalid move!\n"
            <<"The cell may be occupied, or the number may be uesd or belong to the other player.\n " ;
    }
}