#include "four_in_a_row.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include<iomanip>

fourBoard::fourBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}


bool fourBoard::update_board(const bgf::Move<char>& move) {
    
    int y = move.get_y();
    char sym = move.get_symbol();


    if (y<0||y>=columns|| board[0][y] != BLANK) {
        return false;
    }
    for (int i = rows-1; i >= 0; i--) {
        if (board[i][y] == BLANK) {
            board[i][y] = sym;
            n_moves++;
            return true;
           
        }
    }

    return false;
}


bool fourBoard::undo_move(const bgf::Move<char>& move) {
  
    int y = move.get_y();


    if (y<0||y>=columns) {
        return false;
    }

    for (int i = 0; i < rows; i++) {
        if (board[i][y] != BLANK) {
            board[i][y] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}


bool fourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= columns-4; ++j) {
            if ((board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s && board[i][j + 3] == s)) {
                return true;
            }
           
        }
    }
    for (int i = 0; i <= rows-4 ; i++) {
		for (int j = 0; j < columns; j++) {
			if ((board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s && board[i + 3][j] == s)) {
               
				return true;
			}
		}
    }
	for (int i = 0; i <= rows-4; ++i) {
		for (int j = 0; j <= columns-4; ++j) {
			if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s && board[i + 3][j + 3] == s) {
				return true;
			}
			
		}
	}
	for (int i = 0; i <= rows - 4; ++i) {
		for (int j = 3; j < columns; ++j) {
			if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s && board[i + 3][j - 3] == s) {
				return true;
			}
		}
	}
    return false;
}


bool fourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}


std::unique_ptr<bgf::Board<char>> fourBoard::clone() const {
    return std::make_unique<fourBoard>(*this);
}


std::vector<bgf::Move<char>> fourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
 


     
    for (int j:{3,2,4,1,5,0,6}) {
            if (board[0][j] == BLANK) {
                moves.emplace_back(0, j, symbol);
            }
        }
    
    return moves;
}



int fourMinimaxPlayer::evaluate(const fourBoard& board) const {
    int dr[4] = { 0, 1, 1, 1 };     
    int dc[4] = { 1, 0, 1, -1 };
    int score = 0;

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            for (int d = 0; d < 4; d++) {
                if (!board.in_bounds(i + 3 * dr[d], j + 3 * dc[d])) continue;

                int mine = 0, theirs = 0;
                for (int k = 0; k < 4; k++) {
                    char cell = board.get_cell(i + k * dr[d], j + k * dc[d]);
                    if (cell == symbol) mine++;
                    else if (cell != fourBoard::BLANK) theirs++;
                }

                if (mine == 3 && theirs == 0) score += 50;
                if (mine == 2 && theirs == 0) score += 10;
                if (theirs == 3 && mine == 0) score -= 50;
                if (theirs == 2 && mine == 0) score -= 10;
            }
        }
    }
    return score;
}


int fourMinimaxPlayer::minimax(fourBoard& board, int depth, int alpha, int beta, bool myTurn) {
    char otherSymbol = (symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> opponent("opponent", otherSymbol, bgf::PlayerType::HUMAN);

    if (board.is_win(*this))    return 100000 + depth;     
    if (board.is_win(opponent)) return -100000 - depth;   
    if (board.get_n_moves() == 42) return 0;             
    if (depth == 0) return evaluate(board);

    int best = myTurn ? -1000000 : 1000000;

    for (const auto& move : board.get_valid_moves(myTurn ? symbol : otherSymbol)) {
        board.update_board(move);                                     
        int value = minimax(board, depth - 1, alpha, beta, !myTurn);
        board.undo_move(move);                                        

        if (myTurn) {
            best = std::max(best, value);
            alpha = std::max(alpha, best);
        }
        else {
            best = std::min(best, value);
            beta = std::min(beta, best);
        }
        if (alpha >= beta) break;   
    }
    return best;
}


std::optional<bgf::Move<char>> fourMinimaxPlayer::choose_move() {
    if (!get_board_ptr()) return std::nullopt;

    
    auto copy = get_board_ptr()->clone();
    fourBoard& board = static_cast<fourBoard&>(*copy);

    std::optional<bgf::Move<char>> bestMove;
    int bestValue = -1000000;

    for (const auto& move : board.get_valid_moves(symbol)) {
        board.update_board(move);
        int value = minimax(board, DEPTH - 1, -1000000, 1000000, false);
        board.undo_move(move);

        if (value > bestValue) {
            bestValue = value;
            bestMove = move;
        }
    }
    return bestMove;
}


fourConsoleUI::fourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
void fourConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n  ";
    for (std::size_t j = 0; j < matrix[0].size(); ++j)
        std::cout << std::setw(cell_width + 2) << j;

    const std::string line = "\n   " + std::string((cell_width + 2) * matrix[0].size() + 1, '-') + "\n";
    std::cout << line;
    for (std::size_t i = 0; i < matrix.size(); ++i) {
        std::cout << std::setw(2) << i << " |";
        for (char cell : matrix[i])
            std::cout << std::setw(cell_width) << cell << " |";
        std::cout << line;
    }
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> fourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<fourMinimaxPlayer>(name, symbol);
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


std::optional<bgf::Move<char>> fourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter column number (0 to 6): ";


    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number between 0 and 6: ";
    }


    return bgf::Move<char>(0, y, player.get_symbol());
}
