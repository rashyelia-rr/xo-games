#include"sus.h"
#include <algorithm>
#include <iostream>
#include <limits>


SusBoard::SusBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SusBoard::check_sus(int x, int y) const {
	int count = 0;
	
	if (board[x][0] == 'S' && board[x][1] == 'U' && board[x][2] == 'S') {
		count++;
	}
	if (board[0][y] == 'S' && board[1][y] == 'U' && board[2][y] == 'S') {
		count++;
	}
	if (x == y && board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
		count++;
	}
	if (x + y == 2 && board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
		count++;
	}
	return count;
}


bool SusBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();


    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }


    board[x][y] = sym;
    ++n_moves;
	int sus = check_sus(x, y);
	if (sym == 'S') {
		countp1 += sus;
	}
	else {
		countp2 += sus;
	}
    return true;
}


bool SusBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    int sus = check_sus(x, y);
    if (move.get_symbol() == 'S') countp1 -= sus;
    else countp2 -= sus;
    board[x][y] = BLANK;
    --n_moves;
    return true;

   
}


bool SusBoard::is_win(const bgf::Player<char>& player) const {
	if (n_moves!=9) {
		return false;
	}

	if (player.get_symbol() == 'S') {
		return countp1 > countp2;
	}
		return countp2 > countp1;
	
}

bool SusBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    if (player.get_symbol() == 'S') return countp1 < countp2;
    return countp2 < countp1;
}

bool SusBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && countp1 == countp2;
}


std::unique_ptr<bgf::Board<char>> SusBoard::clone() const {
    return std::make_unique<SusBoard>(*this);
}


std::vector<bgf::Move<char>> SusBoard::get_valid_moves(char symbol) const {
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

std::pair<int, double> SusMinimaxPlayer::minimax(SusBoard& board, bool myTurn) {
    char me = symbol;
    char other = (me == 'S') ? 'U' : 'S';

    if (board.get_n_moves() == 9) {
        int diff = board.get_score(me) - board.get_score(other);
        return { diff, static_cast<double>(diff) };
    }

    std::vector<bgf::Move<char>> moves = board.get_valid_moves(myTurn ? me : other);
    std::pair<int, double> best{ -100, -100.0 };
    int worst = 100;
    double total = 0;

    for (const auto& move : moves) {
        board.update_board(move);
        std::pair<int, double> value = minimax(board, !myTurn);
        board.undo_move(move);

        if (myTurn) {
            best = std::max(best, value); 
        }
        else {
            worst = std::min(worst, value.first);
            total += value.second;
        }
    }

    if (myTurn) return best;
    return { worst, total / moves.size() };
}

std::optional<bgf::Move<char>> SusMinimaxPlayer::choose_move() {
    if (!get_board_ptr()) return std::nullopt;

    auto copy = get_board_ptr()->clone();
    SusBoard& board = static_cast<SusBoard&>(*copy);

    std::optional<bgf::Move<char>> bestMove;
    std::pair<int, double> bestValue{ -100, -100.0 };

    for (const auto& move : board.get_valid_moves(symbol)) {
        board.update_board(move);
        std::pair<int, double> value = minimax(board, false);
        board.undo_move(move);

        if (value > bestValue) {
            bestValue = value;
            bestMove = move;
        }
    }
    return bestMove;
}
SusConsoleUI::SusConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

void SusConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> SusConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SusMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };


    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}


std::optional<bgf::Move<char>> SusConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int X, Y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter X and Y (0 to 2): "<<"\n";
    const auto* board = static_cast<const SusBoard*>(player.get_board_ptr());
    if (board) {
        std::cout << "Score  S: " << board->get_score('S')
            << "  U: " << board->get_score('U') << "\n";
    }

    while (!(std::cin >> X >> Y) || X < 0 || X > 2 || Y < 0 || Y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }


    return bgf::Move<char>(X, Y, player.get_symbol());
}